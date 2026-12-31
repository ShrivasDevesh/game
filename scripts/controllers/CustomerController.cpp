#include "CustomerController.h"
#include "../core/SceneHelpers.h"
#include "../managers/AudioManager.h"
#include "../managers/GameSession.h"
#include "Sprite.h"
#include <cmath>

using namespace doriax;

namespace omc {

void CustomerController::init(Scene* targetScene, AudioManager* audio, DoorToggleCb doorCb, DepartedCb departedCb) {
    scene = targetScene;
    audioMgr = audio;
    onDoorToggle = std::move(doorCb);
    onDeparted = std::move(departedCb);

    customerEntity = SceneHelpers::createWorldSprite(
        scene, "ActiveCustomer", "sprites/characters/taxi_driver_sheet.png",
        300.0f, WorldConst::FLOOR_TOP_Y, -0.45f, 48, 72,
        PivotPreset::BOTTOM_CENTER, true, false);
    {
        Sprite spr(scene, customerEntity);
        SceneHelpers::configureCharacterFrames(spr);
        spr.setFrame(0);
    }
    setSpriteVisible(customerEntity, false);

    itemPropEntity = SceneHelpers::createWorldSprite(
        scene, "CounterCustomerItem", "sprites/prop_water_bottle.png",
        1178.0f, 106.0f, 0.55f, 18, 22,
        PivotPreset::BOTTOM_CENTER, true, true);
    setSpriteVisible(itemPropEntity, false);
}

const char* CustomerController::textureForCustomer(CustomerId id) const {
    switch (id) {
        case CustomerId::TAXI_DRIVER:    return "sprites/characters/taxi_driver_sheet.png";
        case CustomerId::STUDENT:        return "sprites/characters/student_sheet.png";
        case CustomerId::ELDERLY_WOMAN:  return "sprites/characters/elderly_sheet.png";
        case CustomerId::MYSTERIOUS_MAN: return "sprites/characters/mysterious_man_sheet.png";
        default:                         return "sprites/characters/taxi_driver_sheet.png";
    }
}

const char* CustomerController::itemTextureForCustomer(CustomerId id) const {
    switch (id) {
        case CustomerId::TAXI_DRIVER:    return "sprites/prop_taxi_items.png";
        case CustomerId::STUDENT:        return "sprites/prop_student_items.png";
        case CustomerId::ELDERLY_WOMAN:  return "sprites/prop_tea_box.png";
        case CustomerId::MYSTERIOUS_MAN: return "sprites/prop_water_bottle.png";
        default:                         return "sprites/prop_water_bottle.png";
    }
}

void CustomerController::setSpriteVisible(Entity e, bool vis) {
    if (scene && e != NULL_ENTITY && scene->isEntityCreated(e)) {
        Object(scene, e).setVisible(vis);
    }
}

void CustomerController::spawn(CustomerId customerId, bool eerieAppearance) {
    if (!scene || !scene->isEntityCreated(customerEntity)) return;

    currentId = customerId;
    eerieLook = eerieAppearance;
    isStreetlightWaiting = false;
    posX = 340.0f;
    facingRight = true;
    phase = WalkPhase::ENTERING_OUTSIDE;
    walkSpeed = (customerId == CustomerId::MYSTERIOUS_MAN) ? 72.0f : 92.0f;
    currentFrame = -1;

    Sprite spr(scene, customerEntity);
    spr.setTexture(textureForCustomer(customerId));
    SceneHelpers::applyPixelArtFilter(spr, false);
    spr.setPosition(posX, WorldConst::EXTERIOR_GROUND_Y, -3.3f);
    spr.setScale(Vector3(1.0f, 1.0f, 1.0f));
    setSpriteVisible(customerEntity, true);
    setSpriteVisible(itemPropEntity, false);

    auto& session = GameSession::instance();
    session.activeCustomer = customerId;
    session.customerAtCounter = false;
    session.customerTransactionPending = false;
    session.customerSpokenTo = false;
}

void CustomerController::placeEscapeFigureAtStreetlight() {
    if (!scene || !scene->isEntityCreated(customerEntity)) return;
    currentId = CustomerId::MYSTERIOUS_MAN;
    phase = WalkPhase::AT_COUNTER;
    isStreetlightWaiting = true;
    eerieLook = true;
    posX = WorldConst::STREETLIGHT_X + 18.0f;
    facingRight = true;

    Sprite spr(scene, customerEntity);
    spr.setTexture(textureForCustomer(CustomerId::MYSTERIOUS_MAN));
    SceneHelpers::applyPixelArtFilter(spr, false);
    spr.setPosition(posX, WorldConst::EXTERIOR_GROUND_Y, -3.1f);
    spr.setScale(Vector3(1.0f, 1.0f, 1.0f));
    spr.setFrame(7); // Shadowy stare
    setSpriteVisible(customerEntity, true);
    setSpriteVisible(itemPropEntity, false);
}

void CustomerController::hideItemOnly() {
    setSpriteVisible(itemPropEntity, false);
}

void CustomerController::startExit(bool vanishInstant) {
    setSpriteVisible(itemPropEntity, false);
    auto& session = GameSession::instance();
    session.customerAtCounter = false;
    session.customerTransactionPending = false;

    if (vanishInstant) {
        phase = WalkPhase::NONE;
        setSpriteVisible(customerEntity, false);
        CustomerId doneId = currentId;
        currentId = CustomerId::NONE;
        session.activeCustomer = CustomerId::NONE;
        if (onDeparted) onDeparted(doneId);
        return;
    }

    facingRight = false;
    phase = WalkPhase::LEAVING_INSIDE;
}

void CustomerController::update(float dt) {
    if (!scene || phase == WalkPhase::NONE || isStreetlightWaiting) {
        return;
    }

    auto& session = GameSession::instance();
    bool moving = false;

    switch (phase) {
        case WalkPhase::ENTERING_OUTSIDE: {
            moving = true;
            posX += walkSpeed * dt;
            if (posX >= 530.0f) {
                if (onDoorToggle) onDoorToggle(true);
                if (audioMgr) audioMgr->playDoorOpen();
                phase = WalkPhase::ENTERING_INSIDE;
            }
            if (scene->isEntityCreated(customerEntity)) {
                Object(scene, customerEntity).setPosition(posX, WorldConst::EXTERIOR_GROUND_Y, -3.1f);
            }
            break;
        }
        case WalkPhase::ENTERING_INSIDE: {
            moving = true;
            posX += walkSpeed * dt;
            if (posX >= 628.0f && posX - walkSpeed * dt < 628.0f) {
                if (onDoorToggle) onDoorToggle(false);
                if (audioMgr) audioMgr->playDoorClose();
            }
            if (posX >= WorldConst::COUNTER_SERVE_X) {
                posX = WorldConst::COUNTER_SERVE_X;
                phase = WalkPhase::AT_COUNTER;
                facingRight = true;
                session.customerAtCounter = true;
                session.customerTransactionPending = true;

                // Place purchased item on counter top
                if (scene->isEntityCreated(itemPropEntity)) {
                    Sprite item(scene, itemPropEntity);
                    item.setTexture(itemTextureForCustomer(currentId));
                    if (currentId == CustomerId::MYSTERIOUS_MAN) {
                        item.setSize(14, 24);
                    } else {
                        item.setSize(18, 20);
                    }
                    SceneHelpers::applyPixelArtFilter(item, true);
                    item.setPosition(1176.0f, 106.0f, 0.55f);
                    setSpriteVisible(itemPropEntity, true);
                }
            }
            if (scene->isEntityCreated(customerEntity)) {
                Object(scene, customerEntity).setPosition(posX, WorldConst::FLOOR_TOP_Y, -0.45f);
            }
            break;
        }
        case WalkPhase::AT_COUNTER: {
            moving = false;
            if (scene->isEntityCreated(customerEntity)) {
                Object(scene, customerEntity).setPosition(posX, WorldConst::FLOOR_TOP_Y, -0.45f);
            }
            break;
        }
        case WalkPhase::LEAVING_INSIDE: {
            moving = true;
            posX -= walkSpeed * dt;
            if (posX <= 575.0f && posX + walkSpeed * dt > 575.0f) {
                if (onDoorToggle) onDoorToggle(true);
                if (audioMgr) audioMgr->playDoorOpen();
                phase = WalkPhase::LEAVING_OUTSIDE;
            }
            if (scene->isEntityCreated(customerEntity)) {
                Object(scene, customerEntity).setPosition(posX, WorldConst::FLOOR_TOP_Y, -0.45f);
            }
            break;
        }
        case WalkPhase::LEAVING_OUTSIDE: {
            moving = true;
            posX -= walkSpeed * dt;
            if (posX <= 505.0f && posX + walkSpeed * dt > 505.0f) {
                if (onDoorToggle) onDoorToggle(false);
                if (audioMgr) audioMgr->playDoorClose();
            }
            if (scene->isEntityCreated(customerEntity)) {
                Object(scene, customerEntity).setPosition(posX, WorldConst::EXTERIOR_GROUND_Y, -3.1f);
            }
            if (posX <= 300.0f) {
                phase = WalkPhase::NONE;
                setSpriteVisible(customerEntity, false);
                CustomerId doneId = currentId;
                currentId = CustomerId::NONE;
                session.activeCustomer = CustomerId::NONE;
                if (onDeparted) onDeparted(doneId);
            }
            break;
        }
        default:
            break;
    }

    updateAnimation(dt, moving);
}

void CustomerController::updateAnimation(float dt, bool moving) {
    if (!scene || !scene->isEntityCreated(customerEntity)) return;

    Sprite spr(scene, customerEntity);
    spr.setScale(Vector3(facingRight ? 1.0f : -1.0f, 1.0f, 1.0f));

    int desired = 0;
    if (moving) {
        animTimer += dt * 6.5f;
        if (animTimer >= 1.0f) {
            animTimer -= 1.0f;
            walkIndex = (walkIndex + 1) % 4;
        }
        desired = 2 + walkIndex;
    } else {
        if (currentId == CustomerId::MYSTERIOUS_MAN && eerieLook) {
            desired = (GameSession::instance().chapter >= 6) ? 7 : 6;
        } else {
            animTimer += dt;
            desired = (std::fmod(animTimer, 2.5f) > 2.0f) ? 1 : 0;
        }
    }

    if (desired != currentFrame) {
        currentFrame = desired;
        spr.setFrame(currentFrame);
    }
}

} // namespace omc
