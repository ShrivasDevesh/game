#pragma once

#include "Doriax.h"
#include "ScriptBase.h"
#include "util/FunctionSubscribe.h"
#include <string>

class PauseSettingsController : public doriax::ScriptBase {
public:
    PauseSettingsController(doriax::Scene* scene, doriax::Entity entity);
    ~PauseSettingsController();

    void onSceneLoaded();
    void onUpdate();
    void onKeyDown(int key, bool repeat, int mods);

private:
    void buildUI();
    void refreshUI();
    void adjustVolume(int channel, float delta);
    void toggleFullscreen();

    bool uiBuilt = false;
    std::string subTagPrefix;

    doriax::Entity masterFillEnt  = NULL_ENTITY;
    doriax::Entity masterValEnt   = NULL_ENTITY;
    doriax::Entity musicFillEnt   = NULL_ENTITY;
    doriax::Entity musicValEnt    = NULL_ENTITY;
    doriax::Entity sfxFillEnt     = NULL_ENTITY;
    doriax::Entity sfxValEnt      = NULL_ENTITY;
    doriax::Entity fullscreenBtn  = NULL_ENTITY;
    doriax::Entity statusMsgEnt   = NULL_ENTITY;
};
