#pragma once

#include "Doriax.h"
#include "ScriptBase.h"
#include "util/FunctionSubscribe.h"
#include <array>
#include <string>

class DialogueController : public doriax::ScriptBase {
public:
    DialogueController(doriax::Scene* scene, doriax::Entity entity);
    ~DialogueController();

    void onSceneLoaded();
    void onUpdate();
    void onKeyDown(int key, bool repeat, int mods);
    void onMouseDown(int button, float x, float y, int mods);

private:
    void buildUI();
    void syncView();

    bool uiBuilt = false;
    std::string subTagPrefix;

    doriax::Entity boxPanelEnt    = NULL_ENTITY;
    doriax::Entity speakerBgEnt   = NULL_ENTITY;
    doriax::Entity speakerTextEnt = NULL_ENTITY;
    doriax::Entity bodyTextEnt    = NULL_ENTITY;
    doriax::Entity hintTextEnt    = NULL_ENTITY;
    std::array<doriax::Entity, 4> choiceBtns{};

    std::string lastSpeaker;
    std::string lastBody;
    int lastVisibleChars = -2;
    int lastChoiceCount = -1;
    int lastSelectedIdx = -1;
};
