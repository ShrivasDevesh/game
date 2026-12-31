#pragma once

#include "Doriax.h"
#include "ScriptBase.h"
#include "ScriptProperty.h"
#include "util/FunctionSubscribe.h"
#include <string>

class StoreSceneController;

class PlayerController : public doriax::ScriptBase {
public:
    DPROPERTY("Walk Speed")
    float walkSpeed = 128.0f;

    DPROPERTY("Camera Smooth Speed")
    float cameraSmooth = 7.5f;

    PlayerController(doriax::Scene* scene, doriax::Entity entity);
    ~PlayerController();

    void onSceneLoaded();
    void onUpdate();
    void onFixedUpdate();

    void setStoreController(StoreSceneController* ctrl) { storeCtrl = ctrl; }
    void setPositionX(float x);
    float getPositionX() const;
    bool isFacingRight() const { return facingRight; }
    void playReachAnim(float duration = 0.35f);
    void forceCameraSnap();

private:
    void ensureSetup();
    void updateAnimation(float dt);
    void updateCamera(float dt);
    void updateFootsteps(float dt);

    StoreSceneController* storeCtrl = nullptr;
    bool setupDone = false;
    bool cameraSnapped = false;

    doriax::Entity spriteEntity = NULL_ENTITY;
    doriax::Entity tileStepSound = NULL_ENTITY;
    doriax::Entity wetStepSound = NULL_ENTITY;

    float moveInput = 0.0f;
    float currentVelX = 0.0f;
    bool facingRight = true;
    int currentFrame = 0;
    float walkAnimTimer = 0.0f;
    int walkStepIndex = 0;
    float idleTimer = 0.0f;
    float reachTimer = 0.0f;
    float footstepTimer = 0.0f;

    float camLeftX = 870.0f;
};
