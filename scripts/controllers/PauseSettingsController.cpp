#include "PauseSettingsController.h"
#include "StoreSceneController.h"
#include "PlayerController.h"
#include "../core/UIHelpers.h"
#include "../managers/GameSession.h"
#include "../managers/SaveLoadManager.h"
#include "Input.h"
#include "SceneManager.h"
#include "Text.h"
#include "Button.h"
#include "Image.h"
#include <algorithm>
#include <cstdio>

using namespace doriax;

PauseSettingsController::PauseSettingsController(Scene* scene, Entity entity)
    : ScriptBase(scene, entity) {
    subTagPrefix = "pause_" + std::to_string(reinterpret_cast<std::uintptr_t>(this));
    REGISTER_ENGINE_EVENT(onSceneLoaded);
    REGISTER_ENGINE_EVENT(onUpdate);
    REGISTER_ENGINE_EVENT(onKeyDown);
}

PauseSettingsController::~PauseSettingsController() {
    if (scene) {
        scene->removeSubscriptionsByTag(subTagPrefix);
    }
    UNREGISTER_ENGINE_EVENT(onSceneLoaded);
    UNREGISTER_ENGINE_EVENT(onUpdate);
    UNREGISTER_ENGINE_EVENT(onKeyDown);
}

void PauseSettingsController::onSceneLoaded() {
}

void PauseSettingsController::buildUI() {
    if (uiBuilt || !scene) return;
    uiBuilt = true;

    using namespace omc::UIHelpers;

    createPanelBox(scene, "PauseDimmer", "ui/panel_dark.png",
                   0.0f, 0.0f, 1280.0f, 720.0f, 2, Vector4(0.03f, 0.04f, 0.06f, 0.78f));

    createPanelBox(scene, "PauseCard", "ui/panel_dark.png",
                   330.0f, 84.0f, 620.0f, 552.0f, 12, Vector4(1, 1, 1, 0.98f));

    createTextLabel(scene, "PauseTitle", "SHIFT PAUSED // SETTINGS", "fonts/mono_bold.ttf", 22,
                    366.0f, 108.0f, 548.0f, false, Vector4(0.95f, 0.80f, 0.44f, 1.0f), TextAlign::CENTER);

    // Master / Music / SFX slider rows
    auto makeVolRow = [&](const std::string& tag, const std::string& label, float y,
                          int channel, Entity& fillOut, Entity& valOut) {
        createTextLabel(scene, tag + "Lbl", label, "fonts/mono_regular.ttf", 16,
                        372.0f, y + 8.0f, 150.0f, false, Vector4(0.88f, 0.90f, 0.88f, 1.0f));

        createActionButton(
            scene, tag + "Minus", "-", "fonts/mono_bold.ttf", 18,
            530.0f, y, 40.0f, 36.0f, subTagPrefix + "_" + tag + "m",
            [this, channel]() { adjustVolume(channel, -0.10f); });

        createPanelBox(scene, tag + "Track", "ui/bar_track.png",
                       582.0f, y + 8.0f, 210.0f, 20.0f, 4, Vector4(1, 1, 1, 1));

        Image fill(scene);
        fill.setEntityOwned(false);
        fill.setName(tag + "Fill");
        fill.setUsingAnchors(false);
        fill.setTexture("ui/bar_fill.png");
        fill.setPatchMargin(3);
        fill.setPosition(585.0f, y + 10.0f, 0.0f);
        fill.setSize(160, 16);
        fillOut = fill.getEntity();

        createActionButton(
            scene, tag + "Plus", "+", "fonts/mono_bold.ttf", 18,
            802.0f, y, 40.0f, 36.0f, subTagPrefix + "_" + tag + "p",
            [this, channel]() { adjustVolume(channel, 0.10f); });

        valOut = createTextLabel(
            scene, tag + "Val", "85%", "fonts/mono_regular.ttf", 15,
            852.0f, y + 8.0f, 64.0f, false, Vector4(0.95f, 0.84f, 0.48f, 1.0f));
    };

    makeVolRow("Master", "Master Volume", 168.0f, 0, masterFillEnt, masterValEnt);
    makeVolRow("Music",  "Music Volume",  224.0f, 1, musicFillEnt,  musicValEnt);
    makeVolRow("Sfx",    "SFX Volume",    280.0f, 2, sfxFillEnt,    sfxValEnt);

    fullscreenBtn = createActionButton(
        scene, "PauseFullscreenBtn", "Fullscreen: OFF", "fonts/mono_regular.ttf", 16,
        372.0f, 342.0f, 536.0f, 42.0f, subTagPrefix + "_fs",
        [this]() { toggleFullscreen(); });

    statusMsgEnt = createTextLabel(
        scene, "PauseStatus", "", "fonts/mono_regular.ttf", 14,
        372.0f, 396.0f, 536.0f, false, Vector4(0.55f, 0.88f, 0.72f, 1.0f), TextAlign::CENTER);

    // Bottom navigation buttons
    createActionButton(
        scene, "PauseResumeBtn", "Resume Shift [ESC]", "fonts/mono_bold.ttf", 16,
        372.0f, 434.0f, 536.0f, 46.0f, subTagPrefix + "_resume",
        []() {
            if (auto* ctrl = StoreSceneController::active()) {
                ctrl->audio().playUiClick();
                ctrl->ui().closeModal();
            }
        });

    createActionButton(
        scene, "PauseSaveBtn", "Save Progress Checkpoint", "fonts/mono_regular.ttf", 16,
        372.0f, 492.0f, 536.0f, 44.0f, subTagPrefix + "_save",
        [this]() {
            if (auto* ctrl = StoreSceneController::active()) {
                ctrl->audio().playUiClick();
                float px = ctrl->getPlayerController()
                               ? ctrl->getPlayerController()->getPositionX()
                               : omc::WorldConst::PLAYER_SPAWN_X;
                omc::SaveLoadManager::saveGame(omc::GameSession::instance().snapshotState(px));
                if (scene->isEntityCreated(statusMsgEnt)) {
                    Text(scene, statusMsgEnt).setText("Progress saved at " + omc::GameSession::instance().formatClockTime());
                }
            }
        });

    createActionButton(
        scene, "PauseMenuBtn", "Return to Main Menu", "fonts/mono_regular.ttf", 16,
        372.0f, 550.0f, 536.0f, 44.0f, subTagPrefix + "_menu",
        []() {
            if (auto* ctrl = StoreSceneController::active()) {
                ctrl->audio().playUiClick();
            }
            omc::GameSession::instance().activeModal = omc::GameModal::NONE;
            SceneManager::loadScene("MainMenu");
        });
}

void PauseSettingsController::adjustVolume(int channel, float delta) {
    auto& cfg = omc::GameSession::instance().settings;
    auto clamp01 = [](float v) { return std::clamp(std::round(v * 10.0f) / 10.0f, 0.0f, 1.0f); };

    if (channel == 0) cfg.masterVolume = clamp01(cfg.masterVolume + delta);
    else if (channel == 1) cfg.musicVolume = clamp01(cfg.musicVolume + delta);
    else cfg.sfxVolume = clamp01(cfg.sfxVolume + delta);

    omc::SaveLoadManager::saveSettings(cfg);
    if (auto* ctrl = StoreSceneController::active()) {
        ctrl->audio().applyVolumesNow();
        ctrl->audio().playUiClick();
    }
    refreshUI();
}

void PauseSettingsController::toggleFullscreen() {
    auto& cfg = omc::GameSession::instance().settings;
    cfg.fullscreen = !cfg.fullscreen;
    omc::SaveLoadManager::saveSettings(cfg);
    omc::SaveLoadManager::applyDisplaySettings(cfg);
    if (auto* ctrl = StoreSceneController::active()) {
        ctrl->audio().playUiClick();
    }
    refreshUI();
}

void PauseSettingsController::refreshUI() {
    if (!uiBuilt || !scene) return;
    const auto& cfg = omc::GameSession::instance().settings;

    auto syncBar = [&](Entity fillEnt, Entity valEnt, float val) {
        if (scene->isEntityCreated(fillEnt)) {
            Image im(scene, fillEnt);
            const unsigned int w = static_cast<unsigned int>(std::max(0.0f, 204.0f * val));
            im.setVisible(w > 2);
            if (w > 2) im.setWidth(w);
        }
        if (scene->isEntityCreated(valEnt)) {
            char buf[16];
            std::snprintf(buf, sizeof(buf), "%d%%", static_cast<int>(std::round(val * 100.0f)));
            Text(scene, valEnt).setText(buf);
        }
    };

    syncBar(masterFillEnt, masterValEnt, cfg.masterVolume);
    syncBar(musicFillEnt,  musicValEnt,  cfg.musicVolume);
    syncBar(sfxFillEnt,    sfxValEnt,    cfg.sfxVolume);

    if (scene->isEntityCreated(fullscreenBtn)) {
        Button(scene, fullscreenBtn).setLabel(
            cfg.fullscreen ? "Display Mode: FULLSCREEN" : "Display Mode: WINDOWED");
    }
}

void PauseSettingsController::onUpdate() {
    if (!scene || !Engine::isSceneRunning(scene)) return;
    buildUI();
    refreshUI();
}

void PauseSettingsController::onKeyDown(int key, bool repeat, int mods) {
    (void)mods;
    if (repeat || !scene || !Engine::isSceneRunning(scene)) return;
    const auto& session = omc::GameSession::instance();
    if (session.activeModal != omc::GameModal::PAUSE) return;
    if (Engine::getSystemTime() < session.modalInputLockUntil) return;

    if (key == D_KEY_ESCAPE || key == D_KEY_P) {
        if (auto* ctrl = StoreSceneController::active()) {
            ctrl->audio().playUiClick();
            ctrl->ui().closeModal();
        }
    }
}
