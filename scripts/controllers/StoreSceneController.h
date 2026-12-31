#pragma once

#include "Doriax.h"
#include "ScriptBase.h"
#include "util/FunctionSubscribe.h"
#include "../managers/AudioManager.h"
#include "../managers/InventoryManager.h"
#include "../managers/DialogueManager.h"
#include "../managers/UIManager.h"
#include "../managers/InteractionManager.h"
#include "../managers/CustomerManager.h"
#include "../managers/HorrorDirector.h"
#include "../managers/StoryManager.h"

class PlayerController;

class StoreSceneController : public doriax::ScriptBase {
public:
    static StoreSceneController* active();

    StoreSceneController(doriax::Scene* scene, doriax::Entity entity);
    ~StoreSceneController();

    void onSceneLoaded();
    void onUpdate();
    void onKeyDown(int key, bool repeat, int mods);

    void setFrontDoorOpen(bool open);
    void setStorageDoorOpen(bool open);
    void setLightState(int index, float intensity, float r = 1.0f, float g = 1.0f, float b = 1.0f);
    void setRadioActive(bool playing);
    void setPhoneRingingVisual(bool ringing);
    void setMonitorAnomaly(bool anomaly);

    PlayerController*     getPlayerController() const { return playerCtrl; }
    omc::AudioManager&    audio()       { return audioMgr; }
    omc::InventoryManager& inventory()  { return inventoryMgr; }
    omc::DialogueManager& dialogue()    { return dialogueMgr; }
    omc::UIManager&       ui()          { return uiMgr; }
    omc::InteractionManager& interactions() { return interactionMgr; }
    omc::CustomerManager& customers()   { return customerMgr; }
    omc::HorrorDirector&  horror()      { return horrorDir; }
    omc::StoryManager&    story()       { return storyMgr; }

private:
    void buildEnvironment();
    void buildPhysicsBounds();
    void buildLighting();
    void setupManagers();

    static StoreSceneController* s_activeInstance;

    bool initialized = false;
    PlayerController* playerCtrl = nullptr;

    // Managers
    omc::AudioManager       audioMgr;
    omc::InventoryManager   inventoryMgr;
    omc::DialogueManager    dialogueMgr;
    omc::UIManager          uiMgr;
    omc::InteractionManager interactionMgr;
    omc::CustomerManager    customerMgr;
    omc::HorrorDirector     horrorDir;
    omc::StoryManager       storyMgr;

    // Interactive/dynamic visual entities
    doriax::Entity frontDoorEntity   = NULL_ENTITY;
    doriax::Entity storageDoorEntity = NULL_ENTITY;
    doriax::Entity neonSignEntity    = NULL_ENTITY;
    doriax::Entity coolerEntity      = NULL_ENTITY;
    doriax::Entity registerEntity    = NULL_ENTITY;
    doriax::Entity phoneEntity       = NULL_ENTITY;
    doriax::Entity radioEntity       = NULL_ENTITY;
    doriax::Entity monitorEntity     = NULL_ENTITY;
    doriax::Entity lockerEntity      = NULL_ENTITY;
    doriax::Entity crateEntity       = NULL_ENTITY;
    doriax::Entity wallClockEntity   = NULL_ENTITY;

    // Colliders
    doriax::Entity floorColliderEntity   = NULL_ENTITY;
    doriax::Entity leftWallCollider      = NULL_ENTITY;
    doriax::Entity rightWallCollider     = NULL_ENTITY;
    doriax::Entity storageBarrierEntity  = NULL_ENTITY;

    // 2D Lights (<= 16 max)
    doriax::Entity streetLightEntity     = NULL_ENTITY;
    doriax::Entity entranceLightEntity   = NULL_ENTITY;
    doriax::Entity aisleLightEntity      = NULL_ENTITY;
    doriax::Entity coolerLightEntity     = NULL_ENTITY;
    doriax::Entity counterLightEntity    = NULL_ENTITY;
    doriax::Entity employeeLightEntity   = NULL_ENTITY;
    doriax::Entity storageLightEntity    = NULL_ENTITY;
};
