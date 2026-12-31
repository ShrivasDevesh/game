#pragma once

#include "Doriax.h"
#include "ScriptBase.h"
#include "util/FunctionSubscribe.h"
#include <array>
#include <string>

class InventoryController : public doriax::ScriptBase {
public:
    InventoryController(doriax::Scene* scene, doriax::Entity entity);
    ~InventoryController();

    void onSceneLoaded();
    void onUpdate();
    void onKeyDown(int key, bool repeat, int mods);

private:
    void buildUI();
    void refreshSelection();

    bool uiBuilt = false;
    std::string subTagPrefix;

    int selectedIndex = 0;
    uint32_t lastClueMask = 0xFFFFFFFFu;
    int lastSelectedIndex = -1;

    std::array<doriax::Entity, 6> slotBtns{};
    doriax::Entity previewImageEnt = NULL_ENTITY;
    doriax::Entity titleTextEnt    = NULL_ENTITY;
    doriax::Entity subtitleTextEnt = NULL_ENTITY;
    doriax::Entity descTextEnt     = NULL_ENTITY;
    doriax::Entity closeBtnEnt     = NULL_ENTITY;
};
