#include "MainMenuController.h"
#include "../core/UIHelpers.h"
#include "../core/SceneHelpers.h"
#include "../managers/GameSession.h"
#include "../managers/SaveLoadManager.h"
#include "Input.h"
#include "SceneManager.h"
#include "AudioSystem.h"
#include "Sound.h"
#include "System.h"
#include "Text.h"
#include "Button.h"
#include "Image.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

using namespace doriax;

MainMenuController::MainMenuController(Scene* scene, Entity entity)
    : ScriptBase(scene, entity) {
    subTagPrefix = "menu_" + std::to_string(reinterpret_cast<std::uintptr_t>(this));
    REGISTER_ENGINE_EVENT(onSceneLoaded);
    REGISTER_ENGINE_EVENT(onUpdate);
    REGISTER_ENGINE_EVENT(onKeyDown);
}

MainMenuController::~MainMenuController() {
    if (scene) {
        scene->removeSubscriptionsByTag(subTagPrefix);
    }
    UNREGISTER_ENGINE_EVENT(onSceneLoaded);
    UNREGISTER_ENGINE_EVENT(onUpdate);
    UNREGISTER_ENGINE_EVENT(onKeyDown);
}

void MainMenuController::onSceneLoaded() {
    auto& session = omc::GameSession::instance();
    session.settings = omc::SaveLoadManager::loadSettings();
    omc::SaveLoadManager::applyDisplaySettings(session.settings);
    omc::SaveLoadManager::loadUnlockedEndings(
        session.endingAUnlocked, session.endingBUnlocked, session.endingCUnlocked);

    buildUI();
    setSettingsVisible(false);
    refreshSettingsUI();
}

void MainMenuController::buildUI() {
    if (uiBuilt || !scene) return;
    uiBuilt = true;

    using namespace omc::UIHelpers;

    // Rain backdrop artwork
    Image bg(scene);
    bg.setEntityOwned(false);
    bg.setName("MenuBackdrop");
    bg.setUsingAnchors(false);
    bg.setTexture("ui/menu_backdrop.png");
    bg.setPosition(0.0f, 0.0f, 0.0f);
    bg.setSize(1280, 720);

    // Ambient sound on menu
    menuRainSnd = omc::SceneHelpers::createSoundEntity(
        scene, "MenuRain", "audio/rain_loop.wav", true,
        0.35f * omc::GameSession::instance().settings.sfxVolume);
    menuClickSnd = omc::SceneHelpers::createSoundEntity(
        scene, "MenuClick", "audio/ui_click.wav", false,
        0.55f * omc::GameSession::instance().settings.sfxVolume);
    if (scene->isEntityCreated(menuRainSnd)) Sound(scene, menuRainSnd).play();

    // --- Main Left Title Panel ---
    auto addMain = [&](Entity e) {
        mainGroupEntities.push_back(e);
        return e;
    };

    addMain(createPanelBox(
        scene, "MenuCard", "ui/panel_dark.png",
        64.0f, 96.0f, 470.0f, 528.0f, 12, Vector4(1, 1, 1, 0.93f)));

    addMain(createTextLabel(
        scene, "MenuTitle", "ONE MORE\nCUSTOMER", "fonts/mono_bold.ttf", 40,
        100.0f, 132.0f, 400.0f, true, Vector4(0.96f, 0.85f, 0.50f, 1.0f)));

    addMain(createTextLabel(
        scene, "MenuSubtitle", "NIGHT OWL CONVENIENCE // 11 PM - 6 AM",
        "fonts/mono_regular.ttf", 14,
        102.0f, 238.0f, 400.0f, false, Vector4(0.56f, 0.82f, 0.84f, 1.0f)));

    const bool hasSave = omc::SaveLoadManager::hasSavedGame();
    std::string contLabel = "Continue Shift";
    if (hasSave) {
        omc::GameSaveState saved = omc::SaveLoadManager::loadGame();
        omc::GameSession tmp = omc::GameSession::instance();
        tmp.clockMinutesFrom23 = saved.clockMinutesFrom23;
        contLabel = "Continue Shift (Ch." + std::to_string(saved.chapter) + " - " + tmp.formatClockTime() + ")";
    }

    continueBtnEnt = addMain(createActionButton(
        scene, "MenuContinueBtn", contLabel, "fonts/mono_regular.ttf", 15,
        100.0f, 286.0f, 398.0f, 48.0f, subTagPrefix + "_cont",
        [this]() {
            if (!omc::SaveLoadManager::hasSavedGame()) return;
            playClick();
            omc::GameSession::instance().continueRequested = true;
            SceneManager::loadScene("NightOwlStore");
        }));
    if (!hasSave) {
        Button(scene, continueBtnEnt).setDisabled(true);
        Button(scene, continueBtnEnt).setLabelColor(0.45f, 0.48f, 0.50f, 0.8f);
    }

    addMain(createActionButton(
        scene, "MenuNewBtn", "New Night Shift", "fonts/mono_bold.ttf", 16,
        100.0f, 348.0f, 398.0f, 48.0f, subTagPrefix + "_new",
        [this]() {
            playClick();
            omc::GameSession::instance().resetNewGame();
            SceneManager::loadScene("NightOwlStore");
        }));

    addMain(createActionButton(
        scene, "MenuSettingsBtn", "Settings", "fonts/mono_regular.ttf", 16,
        100.0f, 410.0f, 398.0f, 48.0f, subTagPrefix + "_cfg",
        [this]() {
            playClick();
            setSettingsVisible(true);
        }));

    addMain(createActionButton(
        scene, "MenuQuitBtn", "Quit Game", "fonts/mono_regular.ttf", 16,
        100.0f, 472.0f, 398.0f, 48.0f, subTagPrefix + "_quit",
        [this]() {
            playClick();
            System::instance().quit();
        }));

    bool ea = false, eb = false, ec = false;
    omc::SaveLoadManager::loadUnlockedEndings(ea, eb, ec);
    const int discovered = (ea ? 1 : 0) + (eb ? 1 : 0) + (ec ? 1 : 0);
    endingsLblEnt = addMain(createTextLabel(
        scene, "MenuFooterInfo",
        "Endings Discovered: " + std::to_string(discovered) + "/3\n[A/D] Walk  |  [E] Interact  |  [I] Clues",
        "fonts/mono_regular.ttf", 13,
        100.0f, 542.0f, 400.0f, true, Vector4(0.66f, 0.72f, 0.74f, 1.0f)));

    // --- Settings Subpanel ---
    auto addSet = [&](Entity e) {
        settingsGroupEntities.push_back(e);
        return e;
    };

    addSet(createPanelBox(
        scene, "MenuCfgCard", "ui/panel_dark.png",
        64.0f, 130.0f, 560.0f, 450.0f, 12, Vector4(1, 1, 1, 0.96f)));

    addSet(createTextLabel(
        scene, "MenuCfgTitle", "AUDIO & DISPLAY SETTINGS", "fonts/mono_bold.ttf", 22,
        100.0f, 160.0f, 488.0f, false, Vector4(0.96f, 0.84f, 0.48f, 1.0f)));

    auto makeVolRow = [&](const std::string& tag, const std::string& label, float y,
                          int channel, Entity& fillOut, Entity& valOut) {
        addSet(createTextLabel(
            scene, tag + "Lbl", label, "fonts/mono_regular.ttf", 16,
            100.0f, y + 8.0f, 145.0f, false, Vector4(0.88f, 0.90f, 0.88f, 1.0f)));

        addSet(createActionButton(
            scene, tag + "Min", "-", "fonts/mono_bold.ttf", 18,
            252.0f, y, 40.0f, 36.0f, subTagPrefix + "_" + tag + "m",
            [this, channel]() { adjustVolume(channel, -0.10f); }));

        addSet(createPanelBox(
            scene, tag + "Trk", "ui/bar_track.png",
            302.0f, y + 8.0f, 194.0f, 20.0f, 4, Vector4(1, 1, 1, 1)));

        Image fill(scene);
        fill.setEntityOwned(false);
        fill.setName(tag + "Fill");
        fill.setUsingAnchors(false);
        fill.setTexture("ui/bar_fill.png");
        fill.setPatchMargin(3);
        fill.setPosition(305.0f, y + 10.0f, 0.0f);
        fill.setSize(160, 16);
        fillOut = addSet(fill.getEntity());

        addSet(createActionButton(
            scene, tag + "Pls", "+", "fonts/mono_bold.ttf", 18,
            504.0f, y, 40.0f, 36.0f, subTagPrefix + "_" + tag + "p",
            [this, channel]() { adjustVolume(channel, 0.10f); }));

        valOut = addSet(createTextLabel(
            scene, tag + "Val", "85%", "fonts/mono_regular.ttf", 15,
            554.0f, y + 8.0f, 58.0f, false, Vector4(0.95f, 0.84f, 0.48f, 1.0f)));
    };

    makeVolRow("MenuMst", "Master", 222.0f, 0, masterFillEnt, masterValEnt);
    makeVolRow("MenuMus", "Music",  282.0f, 1, musicFillEnt,  musicValEnt);
    makeVolRow("MenuSfx", "SFX",    342.0f, 2, sfxFillEnt,    sfxValEnt);

    fsBtnEnt = addSet(createActionButton(
        scene, "MenuFsBtn", "Display Mode: WINDOWED", "fonts/mono_regular.ttf", 16,
        100.0f, 412.0f, 488.0f, 44.0f, subTagPrefix + "_fs",
        [this]() { toggleFullscreen(); }));

    addSet(createActionButton(
        scene, "MenuCfgBack", "Back [ESC]", "fonts/mono_bold.ttf", 16,
        100.0f, 484.0f, 488.0f, 48.0f, subTagPrefix + "_back",
        [this]() {
            playClick();
            setSettingsVisible(false);
        }));
}

void MainMenuController::setSettingsVisible(bool show) {
    showingSettings = show;
    for (Entity e : mainGroupEntities) {
        if (scene->isEntityCreated(e)) Object(scene, e).setVisible(!show);
    }
    for (Entity e : settingsGroupEntities) {
        if (scene->isEntityCreated(e)) Object(scene, e).setVisible(show);
    }
    refreshSettingsUI();
}

void MainMenuController::adjustVolume(int channel, float delta) {
    auto& cfg = omc::GameSession::instance().settings;
    auto clamp01 = [](float v) { return std::clamp(std::round(v * 10.0f) / 10.0f, 0.0f, 1.0f); };

    if (channel == 0) cfg.masterVolume = clamp01(cfg.masterVolume + delta);
    else if (channel == 1) cfg.musicVolume = clamp01(cfg.musicVolume + delta);
    else cfg.sfxVolume = clamp01(cfg.sfxVolume + delta);

    omc::SaveLoadManager::saveSettings(cfg);
    if (scene->isEntityCreated(menuRainSnd)) Sound(scene, menuRainSnd).setVolume(0.35f * cfg.sfxVolume);
    playClick();
    refreshSettingsUI();
}

void MainMenuController::toggleFullscreen() {
    auto& cfg = omc::GameSession::instance().settings;
    cfg.fullscreen = !cfg.fullscreen;
    omc::SaveLoadManager::saveSettings(cfg);
    omc::SaveLoadManager::applyDisplaySettings(cfg);
    playClick();
    refreshSettingsUI();
}

void MainMenuController::refreshSettingsUI() {
    if (!uiBuilt || !scene) return;
    const auto& cfg = omc::GameSession::instance().settings;

    auto syncBar = [&](Entity fillEnt, Entity valEnt, float val) {
        if (scene->isEntityCreated(fillEnt)) {
            Image im(scene, fillEnt);
            const unsigned int w = static_cast<unsigned int>(std::max(0.0f, 188.0f * val));
            im.setVisible(showingSettings && w > 2);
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

    if (scene->isEntityCreated(fsBtnEnt)) {
        Button(scene, fsBtnEnt).setLabel(
            cfg.fullscreen ? "Display Mode: FULLSCREEN" : "Display Mode: WINDOWED");
    }
}

void MainMenuController::playClick() {
    if (scene && scene->isEntityCreated(menuClickSnd)) {
        Sound s(scene, menuClickSnd);
        s.setVolume(0.55f * omc::GameSession::instance().settings.sfxVolume);
        s.play();
    }
}

void MainMenuController::onUpdate() {
    if (!scene || !Engine::isSceneRunning(scene)) return;
    buildUI();
}

void MainMenuController::onKeyDown(int key, bool repeat, int mods) {
    (void)mods;
    if (repeat || !scene || !Engine::isSceneRunning(scene)) return;

    if (showingSettings && key == D_KEY_ESCAPE) {
        playClick();
        setSettingsVisible(false);
    }
}
