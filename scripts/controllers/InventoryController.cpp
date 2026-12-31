#include "InventoryController.h"
#include "StoreSceneController.h"
#include "../core/UIHelpers.h"
#include "../managers/GameSession.h"
#include "Input.h"
#include "Text.h"
#include "Button.h"
#include "Image.h"

using namespace doriax;

InventoryController::InventoryController(Scene* scene, Entity entity)
    : ScriptBase(scene, entity) {
    subTagPrefix = "inv_" + std::to_string(reinterpret_cast<std::uintptr_t>(this));
    slotBtns.fill(NULL_ENTITY);
    REGISTER_ENGINE_EVENT(onSceneLoaded);
    REGISTER_ENGINE_EVENT(onUpdate);
    REGISTER_ENGINE_EVENT(onKeyDown);
}

InventoryController::~InventoryController() {
    if (scene) {
        scene->removeSubscriptionsByTag(subTagPrefix);
    }
    UNREGISTER_ENGINE_EVENT(onSceneLoaded);
    UNREGISTER_ENGINE_EVENT(onUpdate);
    UNREGISTER_ENGINE_EVENT(onKeyDown);
}

void InventoryController::onSceneLoaded() {
    lastSelectedIndex = -1;
    lastClueMask = 0xFFFFFFFFu;
}

void InventoryController::buildUI() {
    if (uiBuilt || !scene) return;
    uiBuilt = true;

    using namespace omc::UIHelpers;

    // Dim backdrop & main evidence binder panel
    createPanelBox(scene, "InvDimmer", "ui/panel_dark.png",
                   0.0f, 0.0f, 1280.0f, 720.0f, 2, Vector4(0.05f, 0.06f, 0.08f, 0.72f));

    createPanelBox(scene, "InvMainPanel", "ui/panel_dark.png",
                   130.0f, 76.0f, 1020.0f, 568.0f, 12, Vector4(1, 1, 1, 0.97f));

    createTextLabel(scene, "InvHeader", "NIGHT SHIFT EVIDENCE & CLUES", "fonts/mono_bold.ttf", 22,
                    166.0f, 100.0f, 600.0f, false, Vector4(0.95f, 0.80f, 0.44f, 1.0f));

    createTextLabel(scene, "InvHint", "[UP/DOWN / CLICK] Select    [I / ESC] Close",
                    "fonts/mono_regular.ttf", 14,
                    690.0f, 106.0f, 420.0f, false, Vector4(0.60f, 0.68f, 0.70f, 1.0f), TextAlign::RIGHT);

    for (int i = 0; i < 6; ++i) {
        const float y = 160.0f + static_cast<float>(i) * 62.0f;
        slotBtns[i] = createActionButton(
            scene, "InvSlotBtn_" + std::to_string(i), "--- [ Undiscovered ] ---",
            "fonts/mono_regular.ttf", 16,
            166.0f, y, 390.0f, 50.0f,
            subTagPrefix + "_s" + std::to_string(i),
            [this, i]() {
                selectedIndex = i;
                if (auto* ctrl = StoreSceneController::active()) ctrl->audio().playUiClick();
                refreshSelection();
            });
    }

    // Right inspector preview card
    createPanelBox(scene, "InvDetailPanel", "ui/panel_dialogue.png",
                   586.0f, 160.0f, 526.0f, 412.0f, 10, Vector4(1, 1, 1, 0.95f));

    Image preview(scene);
    preview.setEntityOwned(false);
    preview.setName("InvCluePreview");
    preview.setUsingAnchors(false);
    preview.setTexture("ui/clue_checklist.png");
    preview.setPosition(670.0f, 182.0f, 0.0f);
    preview.setSize(348, 200);
    previewImageEnt = preview.getEntity();

    titleTextEnt = createTextLabel(
        scene, "InvClueTitle", "No Evidence Selected", "fonts/mono_bold.ttf", 18,
        612.0f, 396.0f, 474.0f, false, Vector4(0.96f, 0.84f, 0.48f, 1.0f));

    subtitleTextEnt = createTextLabel(
        scene, "InvClueSub", "", "fonts/mono_regular.ttf", 13,
        612.0f, 422.0f, 474.0f, false, Vector4(0.60f, 0.78f, 0.82f, 1.0f));

    descTextEnt = createTextLabel(
        scene, "InvClueDesc", "Explore the Night Owl convenience store to uncover clues.",
        "fonts/serif_paper.ttf", 16,
        612.0f, 452.0f, 474.0f, true, Vector4(0.88f, 0.88f, 0.84f, 1.0f));

    closeBtnEnt = createActionButton(
        scene, "InvCloseBtn", "Close Binder [ESC / I]", "fonts/mono_regular.ttf", 15,
        852.0f, 586.0f, 260.0f, 40.0f,
        subTagPrefix + "_close",
        []() {
            if (auto* ctrl = StoreSceneController::active()) {
                ctrl->audio().playUiClick();
                ctrl->ui().closeModal();
            }
        });
}

void InventoryController::refreshSelection() {
    if (!uiBuilt || !scene) return;
    const auto& session = omc::GameSession::instance();
    const auto& catalog = omc::GameSession::getClueCatalog();

    if (session.clueMask == lastClueMask && selectedIndex == lastSelectedIndex) {
        return;
    }
    lastClueMask = session.clueMask;
    lastSelectedIndex = selectedIndex;

    for (int i = 0; i < 6; ++i) {
        const bool unlocked = session.hasClue(static_cast<omc::ClueId>(i));
        if (scene->isEntityCreated(slotBtns[i])) {
            Button btn(scene, slotBtns[i]);
            btn.setDisabled(!unlocked);
            if (unlocked) {
                const std::string prefix = (i == selectedIndex ? "> " : "  ");
                btn.setLabel(prefix + catalog[i].title);
                btn.setLabelColor(i == selectedIndex ? Vector4(0.98f, 0.86f, 0.45f, 1.0f)
                                                     : Vector4(0.88f, 0.90f, 0.88f, 1.0f));
            } else {
                btn.setLabel("  [ Undiscovered Clue ]");
                btn.setLabelColor(0.45f, 0.48f, 0.50f, 0.85f);
            }
        }
    }

    const bool selUnlocked = (selectedIndex >= 0 && selectedIndex < 6) &&
                             session.hasClue(static_cast<omc::ClueId>(selectedIndex));
    if (selUnlocked) {
        const auto& def = catalog[selectedIndex];
        if (scene->isEntityCreated(previewImageEnt)) {
            Image img(scene, previewImageEnt);
            img.setTexture(def.texturePath);
            img.setVisible(true);
        }
        if (scene->isEntityCreated(titleTextEnt))    Text(scene, titleTextEnt).setText(def.title);
        if (scene->isEntityCreated(subtitleTextEnt)) Text(scene, subtitleTextEnt).setText(def.subtitle);
        if (scene->isEntityCreated(descTextEnt))     Text(scene, descTextEnt).setText(def.description);
    } else {
        if (scene->isEntityCreated(previewImageEnt)) Object(scene, previewImageEnt).setVisible(false);
        if (scene->isEntityCreated(titleTextEnt))    Text(scene, titleTextEnt).setText("No Clue Collected Here Yet");
        if (scene->isEntityCreated(subtitleTextEnt)) Text(scene, subtitleTextEnt).setText("Night Owl Night Shift Log");
        if (scene->isEntityCreated(descTextEnt)) {
            Text(scene, descTextEnt).setText(
                "Inspect your shift corkboard, customer receipts, security monitor, locker, and back room crates to gather evidence.");
        }
    }
}

void InventoryController::onUpdate() {
    if (!scene || !Engine::isSceneRunning(scene)) return;
    buildUI();
    refreshSelection();
}

void InventoryController::onKeyDown(int key, bool repeat, int mods) {
    (void)mods;
    if (repeat || !scene || !Engine::isSceneRunning(scene)) return;

    auto* ctrl = StoreSceneController::active();
    const auto& session = omc::GameSession::instance();
    if (!ctrl || session.activeModal != omc::GameModal::INVENTORY) return;
    if (Engine::getSystemTime() < session.modalInputLockUntil) return;

    if (key == D_KEY_ESCAPE || key == D_KEY_I || key == D_KEY_TAB) {
        ctrl->audio().playUiClick();
        ctrl->ui().closeModal();
    } else if (key == D_KEY_UP || key == D_KEY_W) {
        selectedIndex = (selectedIndex + 5) % 6;
        ctrl->audio().playUiClick();
        refreshSelection();
    } else if (key == D_KEY_DOWN || key == D_KEY_S) {
        selectedIndex = (selectedIndex + 1) % 6;
        ctrl->audio().playUiClick();
        refreshSelection();
    }
}
