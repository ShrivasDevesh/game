#pragma once

#include "Doriax.h"
#include "ScriptBase.h"
#include "util/FunctionSubscribe.h"
#include <vector>
#include <string>

class MainMenuController : public doriax::ScriptBase {
public:
    MainMenuController(doriax::Scene* scene, doriax::Entity entity);
    ~MainMenuController();

    void onSceneLoaded();
    void onUpdate();
    void onKeyDown(int key, bool repeat, int mods);

private:
    void buildUI();
    void setSettingsVisible(bool show);
    void refreshSettingsUI();
    void adjustVolume(int channel, float delta);
    void toggleFullscreen();
    void playClick();

    bool uiBuilt = false;
    bool showingSettings = false;
    std::string subTagPrefix;

    std::vector<doriax::Entity> mainGroupEntities;
    std::vector<doriax::Entity> settingsGroupEntities;

    doriax::Entity continueBtnEnt = NULL_ENTITY;
    doriax::Entity endingsLblEnt  = NULL_ENTITY;
    doriax::Entity masterFillEnt  = NULL_ENTITY;
    doriax::Entity masterValEnt   = NULL_ENTITY;
    doriax::Entity musicFillEnt   = NULL_ENTITY;
    doriax::Entity musicValEnt    = NULL_ENTITY;
    doriax::Entity sfxFillEnt     = NULL_ENTITY;
    doriax::Entity sfxValEnt      = NULL_ENTITY;
    doriax::Entity fsBtnEnt       = NULL_ENTITY;

    doriax::Entity menuRainSnd    = NULL_ENTITY;
    doriax::Entity menuClickSnd   = NULL_ENTITY;
};
