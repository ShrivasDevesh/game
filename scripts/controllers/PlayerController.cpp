#include "PlayerController.h"
#include "StoreSceneController.h"
#include "../core/GameTypes.h"
#include "../core/SceneHelpers.h"
#include "../managers/GameSession.h"
#include "Input.h"
#include "Sprite.h"
#include "Body2D.h"
#include "Camera.h"
#include "Sound.h"
#include <algorithm>
#include <cmath>

using namespace doriax;

PlayerController::PlayerController(Scene* scene, Entity entity)
    : ScriptBase(scene, entity) {
    REGISTER_ENGINE_EVENT(onSceneLoaded);
    REGISTER_ENGINE_EVENT(onUpdate);
    REGISTER_ENGINE_EVENT(onFixedUpdate);
}

PlayerController::~PlayerController() {
    UNREGISTER_ENGINE_EVENT(onSceneLoaded);
    UNREGISTER_ENGINE_EVENT(onUpdate);
    UNREGISTER_ENGINE_EVENT(onFixedUpdate);
}

void PlayerController::onSceneLoaded() {
    ensureSetup();
}

void PlayerController::ensureSetup() {
    if (setupDone || !scene || !scene->isEntityCreated(entity)) {
        return;
    }
    setupDone = true;

    const float spawnX = omc::GameSession::instance().spawnPlayerX;

    // Configure Alex's root physics Body2D (bottom-center aligned to floor Y=64)
    Object root(scene, entity);
    root.setPosition(spawnX, omc::WorldConst::FLOOR_TOP_Y, 0.0f);

    Body2D body = root.getBody2D();
    body.removeAllShapes();
    body.setType(BodyType::DYNAMIC);
    body.createCenteredBoxShape(20.0f, 62.0f, Vector2(0.0f, 31.0f), 0.0f);
    body.setShapeFriction(0, 0.0f);
    body.setShapeRestitution(0, 0.0f);
    body.load();
    body.setFixedRotation(true);
    body.setGravityScale(1.0f);
    body.setLinearDamping(0.0f);
    body.setPosition(Vector2(spawnX, omc::WorldConst::FLOOR_TOP_Y));

    // Create visual sprite as a child so facing scale (-1/1) never scales Box2D body
    Sprite spr(scene);
    spr.setEntityOwned(false);
    spr.setName("AlexSprite");
    spr.setTexture("sprites/characters/alex_sheet.png");
    spr.setSize(48, 72);
    spr.setPivotPreset(PivotPreset::BOTTOM_CENTER);
    spr.setPosition(0.0f, 0.0f, 0.0f);
    spr.setTextureScaleFactor(0.0f);
    spr.setReceiveLights(true);
    spr.setReceiveShadows(false);
    omc::SceneHelpers::applyPixelArtFilter(spr, false);
    omc::SceneHelpers::configureCharacterFrames(spr);
    spr.setFrame(0);
    spriteEntity = spr.getEntity();
    root.addChild(spriteEntity);

    // Footstep sound entities
    tileStepSound = omc::SceneHelpers::createSoundEntity(
        scene, "AlexFootstepTile", "audio/footstep_tile.wav", false, 0.45f, false);
    wetStepSound = omc::SceneHelpers::createSoundEntity(
        scene, "AlexFootstepWet", "audio/footstep_wet.wav", false, 0.50f, false);

    forceCameraSnap();
}

void PlayerController::onUpdate() {
    if (!scene || !Engine::isSceneRunning(scene)) {
        return;
    }
    ensureSetup();

    const float dt = Engine::getDeltatime();
    auto& session = omc::GameSession::instance();

    const bool movementBlocked =
        (session.activeModal != omc::GameModal::NONE) ||
        session.storeExitedForEscape;

    if (movementBlocked) {
        moveInput = 0.0f;
    } else {
        float dir = 0.0f;
        if (Input::isKeyPressed(D_KEY_A) || Input::isKeyPressed(D_KEY_LEFT)) {
            dir -= 1.0f;
        }
        if (Input::isKeyPressed(D_KEY_D) || Input::isKeyPressed(D_KEY_RIGHT)) {
            dir += 1.0f;
        }
        moveInput = dir;
        if (dir > 0.1f) {
            facingRight = true;
        } else if (dir < -0.1f) {
            facingRight = false;
        }
    }

    updateAnimation(dt);
    updateFootsteps(dt);
    updateCamera(dt);
}

void PlayerController::onFixedUpdate() {
    if (!scene || !Engine::isSceneRunning(scene) || !setupDone) {
        return;
    }

    Object root(scene, entity);
    Body2D body = root.getBody2D();

    const float targetVelX = moveInput * walkSpeed;
    const float accel = (std::abs(moveInput) > 0.01f) ? 1100.0f : 1400.0f;
    const float fdt = Engine::getUpdateTime();

    if (currentVelX < targetVelX) {
        currentVelX = std::min(targetVelX, currentVelX + accel * fdt);
    } else if (currentVelX > targetVelX) {
        currentVelX = std::max(targetVelX, currentVelX - accel * fdt);
    }

    // Check interior boundary clamps in case door/storage locks apply
    Vector2 pos = body.getPosition();
    const auto& session = omc::GameSession::instance();
    float minX = session.canEscapeThroughDoor ? omc::WorldConst::EXTERIOR_MIN_X
                                              : omc::WorldConst::INTERIOR_MIN_X;
    float maxX = session.storageUnlocked ? omc::WorldConst::INTERIOR_MAX_X
                                         : omc::WorldConst::STORAGE_LOCK_X;

    if (pos.x <= minX && currentVelX < 0.0f) {
        currentVelX = 0.0f;
        pos.x = minX;
        body.setPosition(pos);
    } else if (pos.x >= maxX && currentVelX > 0.0f) {
        currentVelX = 0.0f;
        pos.x = maxX;
        body.setPosition(pos);
    }

    const Vector2 vel = body.getLinearVelocity();
    body.setLinearVelocity(Vector2(currentVelX, vel.y));
}

void PlayerController::updateAnimation(float dt) {
    if (!scene->isEntityCreated(spriteEntity)) {
        return;
    }

    Sprite spr(scene, spriteEntity);
    spr.setScale(Vector3(facingRight ? 1.0f : -1.0f, 1.0f, 1.0f));

    int desiredFrame = 0;
    if (reachTimer > 0.0f) {
        reachTimer -= dt;
        desiredFrame = 6; // Reach / interact pose
    } else if (std::abs(currentVelX) > 12.0f) {
        walkAnimTimer += dt * 7.5f;
        if (walkAnimTimer >= 1.0f) {
            walkAnimTimer -= 1.0f;
            walkStepIndex = (walkStepIndex + 1) % 4;
        }
        desiredFrame = 2 + walkStepIndex; // Frames 2..5
    } else {
        idleTimer += dt;
        desiredFrame = (std::fmod(idleTimer, 2.2f) > 1.75f) ? 1 : 0;
    }

    if (desiredFrame != currentFrame) {
        currentFrame = desiredFrame;
        spr.setFrame(currentFrame);
    }
}

void PlayerController::updateFootsteps(float dt) {
    if (std::abs(currentVelX) <= 18.0f) {
        footstepTimer = 0.08f; // Ready right when walking resumes
        return;
    }
    footstepTimer -= dt;
    if (footstepTimer <= 0.0f) {
        footstepTimer = 0.34f;
        const float px = getPositionX();
        const bool outside = (px < 520.0f);
        const Entity sndEnt = outside ? wetStepSound : tileStepSound;
        if (scene->isEntityCreated(sndEnt)) {
            Sound snd(scene, sndEnt);
            const auto& cfg = omc::GameSession::instance().settings;
            snd.setVolume((outside ? 0.42f : 0.34f) * cfg.sfxVolume);
            snd.play();
        }
    }
}

void PlayerController::updateCamera(float dt) {
    const Entity camEnt = scene->getCamera();
    if (camEnt == NULL_ENTITY || !scene->isEntityCreated(camEnt)) {
        return;
    }

    const float px = getPositionX();
    const float lookAhead = facingRight ? 36.0f : -36.0f;
    float targetCamLeft = (px + lookAhead) - (omc::WorldConst::PIXEL_VIEW_W * 0.5f);

    const auto& session = omc::GameSession::instance();
    const float minCamX = session.canEscapeThroughDoor ? 0.0f : omc::WorldConst::CAMERA_MIN_X;
    const float maxCamX = omc::WorldConst::CAMERA_MAX_X - omc::WorldConst::PIXEL_VIEW_W * 0.5f;
    targetCamLeft = std::clamp(targetCamLeft, minCamX, maxCamX);

    if (!cameraSnapped) {
        camLeftX = targetCamLeft;
        cameraSnapped = true;
    } else {
        const float alpha = 1.0f - std::exp(-cameraSmooth * dt);
        camLeftX += (targetCamLeft - camLeftX) * alpha;
    }

    Camera cam(scene, camEnt);
    cam.setType(CameraType::CAMERA_ORTHO);
    cam.disableTarget();
    cam.setRotation(0.0f, 0.0f, 0.0f);
    cam.setOrtho(0.0f,
                 static_cast<float>(omc::WorldConst::PIXEL_VIEW_W),
                 0.0f,
                 static_cast<float>(omc::WorldConst::PIXEL_VIEW_H),
                 -10.0f,
                 100.0f);
    cam.setPosition(omc::SceneHelpers::roundSnap(camLeftX), 0.0f, 1.0f);
}

void PlayerController::setPositionX(float x) {
    if (!scene || !scene->isEntityCreated(entity)) {
        return;
    }
    Object root(scene, entity);
    Body2D body = root.getBody2D();
    body.setPosition(Vector2(x, omc::WorldConst::FLOOR_TOP_Y));
    forceCameraSnap();
}

float PlayerController::getPositionX() const {
    if (!scene || !scene->isEntityCreated(entity)) {
        return omc::WorldConst::PLAYER_SPAWN_X;
    }
    Object root(scene, entity);
    return root.getPosition().x;
}

void PlayerController::playReachAnim(float duration) {
    reachTimer = duration;
}

void PlayerController::forceCameraSnap() {
    cameraSnapped = false;
    updateCamera(1.0f);
}
