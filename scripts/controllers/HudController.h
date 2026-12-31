#pragma once

#include "Doriax.h"
#include "ScriptBase.h"
#include "util/FunctionSubscribe.h"
#include <string>

class HudController : public doriax::ScriptBase {
public:
    HudController(doriax::Scene* scene, doriax::Entity entity);
    ~HudController();

    void onSceneLoaded();
    void onUpdate();

private:
    void buildUI();

    bool uiBuilt = false;
    std::string subTagPrefix;

    doriax::Entity timeTextEnt      = NULL_ENTITY;
    doriax::Entity chapterTextEnt   = NULL_ENTITY;
    doriax::Entity objectiveTextEnt = NULL_ENTITY;
    doriax::Entity clueBtnEnt       = NULL_ENTITY;
    doriax::Entity pauseBtnEnt      = NULL_ENTITY;
    doriax::Entity promptPanelEnt   = NULL_ENTITY;
    doriax::Entity promptTextEnt    = NULL_ENTITY;
    doriax::Entity toastPanelEnt    = NULL_ENTITY;
    doriax::Entity toastTextEnt     = NULL_ENTITY;

    std::string lastClock;
    std::string lastChapter;
    std::string lastObjective;
    int lastClueCount = -1;
    std::string lastPrompt;
    std::string lastToast;
};
