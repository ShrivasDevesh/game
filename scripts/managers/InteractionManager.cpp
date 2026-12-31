#include "InteractionManager.h"
#include "../core/SceneHelpers.h"
#include "GameSession.h"
#include "StoryManager.h"
#include "UIManager.h"
#include "Sprite.h"
#include <cmath>
#include <limits>

using namespace doriax;

namespace omc {

void InteractionManager::init(Scene* targetScene, StoryManager* story, UIManager* ui) {
    scene = targetScene;
    storyMgr = story;
    uiMgr = ui;
    items.clear();

    items.emplace_back(InteractableId::FRONT_DOOR,      "Front Door",         568.0f, 212.0f, 44.0f);
    items.emplace_back(InteractableId::SNACK_SHELF,     "Snack Shelf",        760.0f, 180.0f, 42.0f);
    items.emplace_back(InteractableId::GOODS_SHELF,     "Supplies Shelf",     880.0f, 180.0f, 42.0f);
    items.emplace_back(InteractableId::DRINK_COOLER,    "Drink Cooler",      1005.0f, 212.0f, 46.0f);
    items.emplace_back(InteractableId::CASH_REGISTER,   "Cash Register",     1150.0f, 154.0f, 40.0f);
    items.emplace_back(InteractableId::COUNTER_SPOT,    "Customer Counter",  1188.0f, 152.0f, 36.0f);
    items.emplace_back(InteractableId::RADIO,           "Store Radio",       1220.0f, 146.0f, 30.0f);
    items.emplace_back(InteractableId::TELEPHONE,       "Store Telephone",   1262.0f, 146.0f, 34.0f);
    items.emplace_back(InteractableId::SECURITY_MON,    "Security Monitor",  1295.0f, 212.0f, 42.0f);
    items.emplace_back(InteractableId::WALL_CLOCK,      "Wall Clock",        1326.0f, 258.0f, 32.0f);
    items.emplace_back(InteractableId::EMPLOYEE_LOCKER, "Employee Locker",   1424.0f, 198.0f, 38.0f);
    items.emplace_back(InteractableId::CORKBOARD,       "Shift Corkboard",   1500.0f, 198.0f, 42.0f);
    items.emplace_back(InteractableId::STORAGE_DOOR,    "Storage Door",      1574.0f, 224.0f, 42.0f);
    items.emplace_back(InteractableId::NEWSPAPER_CRATE, "Old Crate",         1686.0f, 128.0f, 42.0f);
    items.emplace_back(InteractableId::STORAGE_RACK,    "Back Storage Rack", 1808.0f, 192.0f, 46.0f);

    promptBadgeEntity = SceneHelpers::createWorldSprite(
        scene, "InteractPromptBadge", "sprites/prop_prompt_e.png",
        1150.0f, 160.0f, 2.0f, 56, 20,
        PivotPreset::BOTTOM_CENTER, false, true);
    Object(scene, promptBadgeEntity).setVisible(false);
}

bool InteractionManager::isInteractableEnabled(const InteractableObject& item) const {
    const auto& session = GameSession::instance();
    switch (item.getId()) {
        case InteractableId::NEWSPAPER_CRATE:
            return session.storageUnlocked && !session.newspaperFound;
        case InteractableId::STORAGE_RACK:
            return session.storageUnlocked && session.newspaperFound && !session.photoFound;
        case InteractableId::STORAGE_DOOR:
            return !session.storageUnlocked;
        default:
            return true;
    }
}

std::string InteractionManager::buildPromptLabel(InteractableId id) const {
    const auto& session = GameSession::instance();
    switch (id) {
        case InteractableId::FRONT_DOOR:
            if (session.chapter == 6 && session.canEscapeThroughDoor && !session.finalConfrontationReady)
                return "[E] Flee Into the Rain";
            return "[E] Check Front Door";
        case InteractableId::SNACK_SHELF:
            return "[E] Inspect Snack Shelf";
        case InteractableId::GOODS_SHELF:
            return "[E] Inspect Supplies Shelf";
        case InteractableId::DRINK_COOLER:
            return "[E] Check Drink Cooler";
        case InteractableId::CASH_REGISTER:
        case InteractableId::COUNTER_SPOT:
            if (session.customerAtCounter)
                return "[E] Serve Customer at Counter";
            return "[E] Inspect Cash Register";
        case InteractableId::RADIO:
            return session.radioDisabledByHorror ? "[E] Check Static Radio" : "[E] Listen to Radio";
        case InteractableId::TELEPHONE:
            return session.phoneRinging ? "[E] Answer Ringing Phone" : "[E] Check Telephone";
        case InteractableId::SECURITY_MON:
            return "[E] View Security Camera Monitor";
        case InteractableId::WALL_CLOCK:
            return "[E] Check Wall Clock (" + session.formatClockTime() + ")";
        case InteractableId::EMPLOYEE_LOCKER:
            return "[E] Search Employee Locker";
        case InteractableId::CORKBOARD:
            return "[E] Read Shift Corkboard";
        case InteractableId::STORAGE_DOOR:
            return session.hasClue(ClueId::STORAGE_KEY)
                ? "[E] Unlock Storage Door"
                : "[E] Inspect Locked Storage Door";
        case InteractableId::NEWSPAPER_CRATE:
            return "[E] Search Old Wooden Crate";
        case InteractableId::STORAGE_RACK:
            return "[E] Inspect Back Storage Rack";
        default:
            return "";
    }
}

void InteractionManager::update(float dt, float playerX) {
    if (!scene) return;
    bobTimer += dt;

    const auto& session = GameSession::instance();
    if (session.activeModal != GameModal::NONE || session.storeExitedForEscape) {
        nearestId = InteractableId::NONE;
        if (scene->isEntityCreated(promptBadgeEntity)) {
            Object(scene, promptBadgeEntity).setVisible(false);
        }
        if (uiMgr) uiMgr->setPromptText("");
        return;
    }

    float bestDist = std::numeric_limits<float>::max();
    const InteractableObject* bestObj = nullptr;

    for (const auto& item : items) {
        if (!isInteractableEnabled(item)) {
            continue;
        }
        float d = std::abs(playerX - item.getX());
        // Slightly prioritize ringing phone or active counter customer when standing behind counter
        if (item.getId() == InteractableId::TELEPHONE && session.phoneRinging && d <= item.getRadius()) {
            d -= 12.0f;
        } else if ((item.getId() == InteractableId::CASH_REGISTER || item.getId() == InteractableId::COUNTER_SPOT) &&
                   session.customerAtCounter && d <= item.getRadius()) {
            d -= 10.0f;
        }
        if (d <= item.getRadius() && d < bestDist) {
            bestDist = d;
            bestObj = &item;
        }
    }

    if (bestObj) {
        nearestId = bestObj->getId();
        if (scene->isEntityCreated(promptBadgeEntity)) {
            Object badge(scene, promptBadgeEntity);
            badge.setVisible(true);
            const float bobY = std::sin(bobTimer * 5.0f) * 2.0f;
            badge.setPosition(bestObj->getX(), bestObj->getPromptY() + bobY, 2.0f);
        }
        if (uiMgr) {
            uiMgr->setPromptText(buildPromptLabel(nearestId));
        }
    } else {
        nearestId = InteractableId::NONE;
        if (scene->isEntityCreated(promptBadgeEntity)) {
            Object(scene, promptBadgeEntity).setVisible(false);
        }
        if (uiMgr) {
            uiMgr->setPromptText("");
        }
    }
}

void InteractionManager::triggerCurrentInteraction(float playerX) {
    if (nearestId != InteractableId::NONE && storyMgr) {
        storyMgr->handleInteract(nearestId, playerX);
    }
}

} // namespace omc
