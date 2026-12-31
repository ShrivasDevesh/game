#pragma once

#include "Doriax.h"
#include "ScriptBase.h"
#include "util/FunctionSubscribe.h"
#include <string>

class CctvController : public doriax::ScriptBase {
public:
    CctvController(doriax::Scene* scene, doriax::Entity entity);
    ~CctvController();

    void onSceneLoaded();
    void onUpdate();
    void onKeyDown(int key, bool repeat, int mods);

private:
    void buildUI();
    void syncFeed();
    void closeMonitor();

    bool uiBuilt = false;
    std::string subTagPrefix;

    doriax::Entity screenImgEnt  = NULL_ENTITY;
    doriax::Entity camHeaderEnt  = NULL_ENTITY;
    doriax::Entity captionTxtEnt = NULL_ENTITY;
    doriax::Entity closeBtnEnt   = NULL_ENTITY;
    int lastFeedMode = -1;
};
