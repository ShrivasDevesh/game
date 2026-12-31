#include "StoreSceneController.h"
#include "PlayerController.h"
#include "../core/GameTypes.h"
#include "../core/SceneHelpers.h"
#include "../managers/GameSession.h"
#include "../managers/SaveLoadManager.h"
#include "Input.h"
#include "Sprite.h"
#include "Body2D.h"
#include "Light2D.h"
#include <algorithm>
#include <cmath>

using namespace doriax;

StoreSceneController* StoreSceneController::s_activeInstance = nullptr;

StoreSceneController* StoreSceneController::active() {
    return s_activeInstance;
}

StoreSceneController::StoreSceneController(Scene* scene, Entity entity)
    : ScriptBase(scene, entity) {
    s_activeInstance = this;
    REGISTER_ENGINE_EVENT(onSceneLoaded);
    REGISTER_ENGINE_EVENT(onUpdate);
    REGISTER_ENGINE_EVENT(onKeyDown);
}

StoreSceneController::~StoreSceneController() {
    if (s_activeInstance == this) {
        s_activeInstance = nullptr;
    }
    UNREGISTER_ENGINE_EVENT(onSceneLoaded);
    UNREGISTER_ENGINE_EVENT(onUpdate);
    UNREGISTER_ENGINE_EVENT(onKeyDown);
}

void StoreSceneController::onSceneLoaded() {
    if (initialized || !scene) {
        return;
    }
    initialized = true;

    // Load settings once cleanly and honor requested saved game if Continue was chosen
    auto& session = omc::GameSession::instance();
    session.settings = omc::SaveLoadManager::loadSettings();
    omc::SaveLoadManager::applyDisplaySettings(session.settings);
    if (session.continueRequested) {
        session.continueRequested = false;
        omc::GameSaveState saved = omc::SaveLoadManager::loadGame();
        if (saved.valid) {
            session.applyLoadedState(saved);
        }
    }

    Entity pEnt = scene->findEntity("Alex");
    if (pEnt != NULL_ENTITY) {
        ScriptComponent* sc = scene->findComponent<ScriptComponent>(pEnt);
        if (sc) {
            for (auto& entry : sc->scripts) {
                if (entry.className == "PlayerController" && entry.instance) {
                    playerCtrl = static_cast<PlayerController*>(entry.instance);
                    playerCtrl->setStoreController(this);
                }
            }
        }
    }

    buildEnvironment();
    buildPhysicsBounds();
    buildLighting();
    setupManagers();

    if (playerCtrl) {
        playerCtrl->setPositionX(session.spawnPlayerX);
    }

    storyMgr.onSceneReady();
    Log::print("OMC: NightOwlStore initialized cleanly (chapter=%d)", session.chapter);
}

void StoreSceneController::buildEnvironment() {
    using namespace omc::SceneHelpers;

    createWorldSprite(
        scene, "ExteriorBackdrop", "sprites/exterior_night.png",
        0.0f, 0.0f, -5.0f, 1920, 360,
        PivotPreset::BOTTOM_LEFT, true, false
    );

    createWorldSprite(
        scene, "StreetlightProp", "sprites/prop_streetlight.png",
        210.0f, 70.0f, -3.2f, 48, 224,
        PivotPreset::BOTTOM_LEFT, true, true
    );

    createWorldSprite(
        scene, "StoreInterior", "sprites/store_interior.png",
        480.0f, 0.0f, -2.0f, 1440, 360,
        PivotPreset::BOTTOM_LEFT, true, true
    );

    auto makeAnimated2Frame = [&](const std::string& name, const std::string& tex,
                                  float x, float y, float z,
                                  unsigned int fw, unsigned int fh,
                                  bool receiveLights = true, bool blend = false) {
        Entity e = createWorldSprite(scene, name, tex, x, y, z, fw, fh,
                                     PivotPreset::BOTTOM_LEFT, receiveLights, blend);
        Sprite spr(scene, e);
        spr.addFrame(0, "off", Rect(0.0f, 0.0f, static_cast<float>(fw), static_cast<float>(fh)));
        spr.addFrame(1, "on",  Rect(static_cast<float>(fw), 0.0f, static_cast<float>(fw), static_cast<float>(fh)));
        spr.setFrame(0);
        return e;
    };

    frontDoorEntity = makeAnimated2Frame(
        "PropFrontDoor", "sprites/prop_front_door.png",
        536.0f, 64.0f, -1.5f, 64, 144, true, true);

    // Self-lit glowing neon sign aligned above storefront glass window
    neonSignEntity = makeAnimated2Frame(
        "PropNeonSign", "sprites/prop_neon_sign.png",
        536.0f, 266.0f, -1.0f, 96, 32, false, true);
    Sprite(scene, neonSignEntity).setFrame(1);

    createWorldSprite(
        scene, "PropSnackShelf", "sprites/prop_shelf_snacks.png",
        716.0f, 64.0f, -1.2f, 88, 108,
        PivotPreset::BOTTOM_LEFT, true, true);

    createWorldSprite(
        scene, "PropGoodsShelf", "sprites/prop_shelf_goods.png",
        836.0f, 64.0f, -1.2f, 88, 108,
        PivotPreset::BOTTOM_LEFT, true, true);

    coolerEntity = makeAnimated2Frame(
        "PropDrinkCooler", "sprites/prop_cooler.png",
        960.0f, 64.0f, -1.2f, 92, 144, true, false);
    Sprite(scene, coolerEntity).setFrame(1);

    createWorldSprite(
        scene, "PropCounterBack", "sprites/prop_counter_back.png",
        1120.0f, 64.0f, -1.3f, 176, 136,
        PivotPreset::BOTTOM_LEFT, true, false);

    createWorldSprite(
        scene, "PropCounterFront", "sprites/prop_counter.png",
        1116.0f, 64.0f, 0.4f, 180, 42,
        PivotPreset::BOTTOM_LEFT, true, false);

    registerEntity = makeAnimated2Frame(
        "PropCashRegister", "sprites/prop_register.png",
        1132.0f, 106.0f, 0.5f, 40, 36, true, true);

    radioEntity = makeAnimated2Frame(
        "PropRadio", "sprites/prop_radio.png",
        1202.0f, 106.0f, 0.5f, 36, 24, true, true);
    Sprite(scene, radioEntity).setFrame(1);

    phoneEntity = makeAnimated2Frame(
        "PropTelephone", "sprites/prop_phone.png",
        1248.0f, 106.0f, 0.5f, 28, 24, true, true);

    monitorEntity = makeAnimated2Frame(
        "PropSecurityMonitor", "sprites/prop_monitor.png",
        1274.0f, 168.0f, -1.0f, 42, 36, true, true);

    wallClockEntity = createWorldSprite(
        scene, "PropWallClock", "sprites/prop_wall_clock.png",
        1304.0f, 214.0f, -1.1f, 40, 40,
        PivotPreset::BOTTOM_LEFT, true, true);

    lockerEntity = makeAnimated2Frame(
        "PropEmployeeLocker", "sprites/prop_locker.png",
        1402.0f, 64.0f, -1.2f, 44, 128, true, false);

    createWorldSprite(
        scene, "PropCorkboard", "sprites/prop_corkboard.png",
        1464.0f, 134.0f, -1.1f, 72, 56,
        PivotPreset::BOTTOM_LEFT, true, false);

    storageDoorEntity = makeAnimated2Frame(
        "PropStorageDoor", "sprites/prop_storage_door.png",
        1572.0f, 64.0f, -1.1f, 56, 156, true, true);

    crateEntity = makeAnimated2Frame(
        "PropNewspaperCrate", "sprites/prop_crate_newspaper.png",
        1658.0f, 64.0f, -1.1f, 56, 48, true, false);

    createWorldSprite(
        scene, "PropStorageRack", "sprites/prop_storage_rack.png",
        1770.0f, 64.0f, -1.1f, 76, 120,
        PivotPreset::BOTTOM_LEFT, true, true);
}

void StoreSceneController::buildPhysicsBounds() {
    auto makeStaticBox = [&](const std::string& name, float cx, float cy, float w, float h) {
        Object obj(scene);
        obj.setEntityOwned(false);
        obj.setName(name);
        obj.setPosition(cx, cy, 0.0f);
        Body2D body = obj.getBody2D();
        body.setType(BodyType::STATIC);
        body.createCenteredBoxShape(w, h);
        body.setShapeFriction(0, 0.0f);
        body.load();
        return obj.getEntity();
    };

    floorColliderEntity  = makeStaticBox("FloorCollider", 960.0f, 32.0f, 1960.0f, 64.0f);
    leftWallCollider     = makeStaticBox("WestWallCollider", 16.0f, 180.0f, 32.0f, 360.0f);
    rightWallCollider    = makeStaticBox("EastWallCollider", 1906.0f, 180.0f, 32.0f, 360.0f);
    storageBarrierEntity = makeStaticBox("StorageDoorBarrier", 1568.0f, 140.0f, 20.0f, 152.0f);

    if (omc::GameSession::instance().storageUnlocked &&
        scene->isEntityCreated(storageBarrierEntity)) {
        Object(scene, storageBarrierEntity).getBody2D().setEnabled(false);
        setStorageDoorOpen(true);
    }
}

void StoreSceneController::buildLighting() {
    using namespace omc::SceneHelpers;

    scene->setBackgroundColor(0.015f, 0.02f, 0.035f, 1.0f);
    scene->setAmbientLight2D(0.18f, Vector3(0.22f, 0.27f, 0.38f));
    scene->setShadow2DQuality(ShadowQuality::LOW);

    streetLightEntity = createPointLight2D(
        scene, "LightStreetlamp", 234.0f, 272.0f,
        0.98f, 0.72f, 0.38f, 1.20f, 300.0f, 1.5f);

    entranceLightEntity = createPointLight2D(
        scene, "LightEntranceNeon", 574.0f, 232.0f,
        0.48f, 0.88f, 0.92f, 0.95f, 240.0f, 1.6f);

    aisleLightEntity = createPointLight2D(
        scene, "LightAisleFluorescent", 815.0f, 250.0f,
        0.84f, 0.93f, 0.88f, 1.05f, 280.0f, 1.45f);

    coolerLightEntity = createPointLight2D(
        scene, "LightCoolerGlow", 1005.0f, 142.0f,
        0.45f, 0.85f, 0.98f, 0.85f, 185.0f, 1.5f);

    counterLightEntity = createPointLight2D(
        scene, "LightCounterFluorescent", 1205.0f, 250.0f,
        0.92f, 0.94f, 0.84f, 1.15f, 290.0f, 1.4f);

    employeeLightEntity = createPointLight2D(
        scene, "LightEmployeeHall", 1455.0f, 245.0f,
        0.78f, 0.86f, 0.76f, 0.85f, 235.0f, 1.65f);

    storageLightEntity = createPointLight2D(
        scene, "LightStorageBulb", 1745.0f, 242.0f,
        0.88f, 0.66f, 0.40f, 0.75f, 240.0f, 1.7f);
}

void StoreSceneController::setupManagers() {
    audioMgr.init(scene);
    inventoryMgr.init(&audioMgr);
    uiMgr.init(scene);

    dialogueMgr.init(&uiMgr, &audioMgr, [this](const std::string& tag) {
        storyMgr.handleDialogueAction(tag);
    });

    customerMgr.init(
        scene, &audioMgr,
        [this](bool open) { setFrontDoorOpen(open); },
        [this](omc::CustomerId id) { storyMgr.onCustomerDeparted(id); }
    );

    horrorDir.init(
        scene, &audioMgr,
        [this](int idx, float i, float r, float g, float b) { setLightState(idx, i, r, g, b); },
        [this](bool open) { setFrontDoorOpen(open); },
        [this](bool playing) { setRadioActive(playing); },
        [this](bool ringing) { setPhoneRingingVisual(ringing); }
    );

    storyMgr.init(
        &audioMgr, &inventoryMgr, &dialogueMgr, &customerMgr, &horrorDir, &uiMgr,
        [this](bool open) { setStorageDoorOpen(open); },
        [this](bool anomaly) { setMonitorAnomaly(anomaly); }
    );

    interactionMgr.init(scene, &storyMgr, &uiMgr);
}

void StoreSceneController::onUpdate() {
    if (!scene || !Engine::isSceneRunning(scene) || !initialized) {
        return;
    }
    const float dt = Engine::getDeltatime();
    const float px = playerCtrl ? playerCtrl->getPositionX() : omc::WorldConst::PLAYER_SPAWN_X;

    audioMgr.update(px, dt);
    dialogueMgr.update(dt);
    customerMgr.update(dt);
    horrorDir.update(dt, px);
    storyMgr.update(dt, px);
    interactionMgr.update(dt, px);
}

void StoreSceneController::onKeyDown(int key, bool repeat, int mods) {
    (void)mods;
    if (repeat || !scene || !Engine::isSceneRunning(scene) || !initialized) {
        return;
    }

    auto& session = omc::GameSession::instance();
    if (Engine::getSystemTime() < session.modalInputLockUntil) {
        return;
    }
    const float px = playerCtrl ? playerCtrl->getPositionX() : omc::WorldConst::PLAYER_SPAWN_X;

    if (session.activeModal == omc::GameModal::NONE) {
        if (key == D_KEY_E) {
            if (interactionMgr.getNearestId() != omc::InteractableId::NONE) {
                if (playerCtrl) playerCtrl->playReachAnim(0.32f);
                interactionMgr.triggerCurrentInteraction(px);
            }
        } else if (key == D_KEY_I || key == D_KEY_TAB) {
            audioMgr.playUiClick();
            uiMgr.openModal(omc::GameModal::INVENTORY);
        } else if (key == D_KEY_ESCAPE || key == D_KEY_P) {
            audioMgr.playUiClick();
            uiMgr.openModal(omc::GameModal::PAUSE);
        }
    }
}

void StoreSceneController::setFrontDoorOpen(bool open) {
    if (scene->isEntityCreated(frontDoorEntity)) {
        Sprite(scene, frontDoorEntity).setFrame(open ? 1 : 0);
    }
}

void StoreSceneController::setStorageDoorOpen(bool open) {
    if (scene->isEntityCreated(storageDoorEntity)) {
        Sprite(scene, storageDoorEntity).setFrame(open ? 1 : 0);
    }
    if (scene->isEntityCreated(storageBarrierEntity)) {
        Object(scene, storageBarrierEntity).getBody2D().setEnabled(!open);
    }
}

void StoreSceneController::setLightState(int index, float intensity, float r, float g, float b) {
    Entity target = NULL_ENTITY;
    switch (index) {
        case 0: target = streetLightEntity; break;
        case 1: target = entranceLightEntity; break;
        case 2: target = aisleLightEntity; break;
        case 3: target = coolerLightEntity; break;
        case 4: target = counterLightEntity; break;
        case 5: target = employeeLightEntity; break;
        case 6: target = storageLightEntity; break;
        default: break;
    }
    if (target != NULL_ENTITY && scene->isEntityCreated(target)) {
        Light2D l(scene, target);
        l.setIntensity(intensity);
        l.setColor(r, g, b);
    }
}

void StoreSceneController::setRadioActive(bool playing) {
    if (scene->isEntityCreated(radioEntity)) {
        Sprite(scene, radioEntity).setFrame(playing ? 1 : 0);
    }
}

void StoreSceneController::setPhoneRingingVisual(bool ringing) {
    if (scene->isEntityCreated(phoneEntity)) {
        Sprite(scene, phoneEntity).setFrame(ringing ? 1 : 0);
    }
}

void StoreSceneController::setMonitorAnomaly(bool anomaly) {
    if (scene->isEntityCreated(monitorEntity)) {
        Sprite(scene, monitorEntity).setFrame(anomaly ? 1 : 0);
    }
}
