#pragma once

#include "Doriax.h"
#include "ScriptBase.h"
#include "util/FunctionSubscribe.h"
#include <string>

class EndingController : public doriax::ScriptBase {
public:
    EndingController(doriax::Scene* scene, doriax::Entity entity);
    ~EndingController();

    void onSceneLoaded();
    void onUpdate();

private:
    void buildUI();
    void syncEndingContent();

    bool uiBuilt = false;
    std::string subTagPrefix;

    doriax::Entity artImgEnt      = NULL_ENTITY;
    doriax::Entity titleTxtEnt    = NULL_ENTITY;
    doriax::Entity subtitleTxtEnt = NULL_ENTITY;
    doriax::Entity bodyTxtEnt     = NULL_ENTITY;
    doriax::Entity unlockedTxtEnt = NULL_ENTITY;
    int lastSyncedEnding = -1;
};
