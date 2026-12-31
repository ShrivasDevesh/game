#include "CctvController.h"
#include "StoreSceneController.h"
#include "../core/UIHelpers.h"
#include "../managers/GameSession.h"
#include "Input.h"
#include "Text.h"
#include "Image.h"

using namespace doriax;

CctvController::CctvController(Scene* scene, Entity entity)
    : ScriptBase(scene, entity) {
    subTagPrefix = "cctv_" + std::to_string(reinterpret_cast<std::uintptr_t>(this));
    REGISTER_ENGINE_EVENT(onSceneLoaded);
    REGISTER_ENGINE_EVENT(onUpdate);
    REGISTER_ENGINE_EVENT(onKeyDown);
}

CctvController::~CctvController() {
    if (scene) {
        scene->removeSubscriptionsByTag(subTagPrefix);
    }
    UNREGISTER_ENGINE_EVENT(onSceneLoaded);
    UNREGISTER_ENGINE_EVENT(onUpdate);
    UNREGISTER_ENGINE_EVENT(onKeyDown);
}

void CctvController::onSceneLoaded() {
    lastFeedMode = -1;
}

void CctvController::buildUI() {
    if (uiBuilt || !scene) return;
    uiBuilt = true;

    using namespace omc::UIHelpers;

    createPanelBox(scene, "CctvBackdrop", "ui/panel_dark.png",
                   0.0f, 0.0f, 1280.0f, 720.0f, 2, Vector4(0.03f, 0.04f, 0.06f, 0.80f));

    createPanelBox(scene, "CctvFrame", "ui/panel_dark.png",
                   176.0f, 64.0f, 928.0f, 592.0f, 12, Vector4(1, 1, 1, 0.98f));

    camHeaderEnt = createTextLabel(
        scene, "CctvHeader", "NIGHT OWL SECURITY SYSTEM // CAM-02",
        "fonts/mono_bold.ttf", 20,
        210.0f, 84.0f, 860.0f, false, Vector4(0.45f, 0.92f, 0.56f, 1.0f));

    Image feed(scene);
    feed.setEntityOwned(false);
    feed.setName("CctvFeedImage");
    feed.setUsingAnchors(false);
    feed.setTexture("ui/cctv_normal.png");
    feed.setPosition(240.0f, 126.0f, 0.0f);
    feed.setSize(800, 450);
    screenImgEnt = feed.getEntity();

    captionTxtEnt = createTextLabel(
        scene, "CctvCaption", "", "fonts/mono_regular.ttf", 15,
        210.0f, 590.0f, 620.0f, true, Vector4(0.84f, 0.90f, 0.84f, 1.0f));

    closeBtnEnt = createActionButton(
        scene, "CctvCloseBtn", "Power Off Monitor [E / ESC]", "fonts/mono_regular.ttf", 15,
        838.0f, 592.0f, 240.0f, 42.0f,
        subTagPrefix + "_close",
        [this]() { closeMonitor(); });
}

void CctvController::syncFeed() {
    if (!uiBuilt || !scene) return;
    const auto& session = omc::GameSession::instance();

    int mode = 0; // Normal
    if (session.chapter == 6 && session.finalConfrontationReady) {
        mode = 2; // Ending B 6AM reflection
    } else if (session.chapter >= 4) {
        mode = 1; // Empty counter anomaly playback
    }

    if (mode == lastFeedMode) return;
    lastFeedMode = mode;

    if (mode == 0) {
        if (scene->isEntityCreated(screenImgEnt)) Image(scene, screenImgEnt).setTexture("ui/cctv_normal.png");
        if (scene->isEntityCreated(camHeaderEnt)) {
            Text(scene, camHeaderEnt).setText("CAM-02 COUNTER VIEW // LIVE (" + session.formatClockTime() + ")");
        }
        if (scene->isEntityCreated(captionTxtEnt)) {
            Text(scene, captionTxtEnt).setText("Feed nominal. Counter aisle clear; rain streaks across exterior window.");
        }
    } else if (mode == 1) {
        if (scene->isEntityCreated(screenImgEnt)) Image(scene, screenImgEnt).setTexture("ui/cctv_missing.png");
        if (scene->isEntityCreated(camHeaderEnt)) {
            Text(scene, camHeaderEnt).setText("CAM-02 PLAYBACK ARCHIVE // 00:02 AM - 03:01 AM");
            Text(scene, camHeaderEnt).setColor(0.95f, 0.45f, 0.42f, 1.0f);
        }
        if (scene->isEntityCreated(captionTxtEnt)) {
            Text(scene, captionTxtEnt).setText(
                "ANOMALY LOGGED: Clerk rings up water bottle #0047. Counter opposite is completely empty.");
        }
    } else {
        if (scene->isEntityCreated(screenImgEnt)) Image(scene, screenImgEnt).setTexture("ui/cctv_reflection.png");
        if (scene->isEntityCreated(camHeaderEnt)) {
            Text(scene, camHeaderEnt).setText("CAM-02 LIVE // 06:00 AM -- SIGNAL INTERFERENCE");
            Text(scene, camHeaderEnt).setColor(0.96f, 0.34f, 0.36f, 1.0f);
        }
        if (scene->isEntityCreated(captionTxtEnt)) {
            Text(scene, captionTxtEnt).setText(
                "Alex stands alone at the register... Behind his reflection in the glass, a dark coat waits.");
        }
    }
}

void CctvController::closeMonitor() {
    auto* ctrl = StoreSceneController::active();
    if (!ctrl) return;
    ctrl->audio().playUiClick();
    ctrl->ui().closeModal();
    ctrl->story().onCctvClosed();
}

void CctvController::onUpdate() {
    if (!scene || !Engine::isSceneRunning(scene)) return;
    buildUI();
    syncFeed();
}

void CctvController::onKeyDown(int key, bool repeat, int mods) {
    (void)mods;
    if (repeat || !scene || !Engine::isSceneRunning(scene)) return;
    const auto& session = omc::GameSession::instance();
    if (session.activeModal != omc::GameModal::CCTV) return;
    if (Engine::getSystemTime() < session.modalInputLockUntil) return;

    if (key == D_KEY_ESCAPE || key == D_KEY_E || key == D_KEY_SPACE || key == D_KEY_ENTER) {
        closeMonitor();
    }
}
