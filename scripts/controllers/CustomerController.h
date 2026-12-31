#pragma once

#include "../core/GameTypes.h"
#include "Doriax.h"
#include <functional>

namespace omc {

class AudioManager;

class CustomerController {
public:
    enum class WalkPhase {
        NONE,
        ENTERING_OUTSIDE,
        ENTERING_INSIDE,
        AT_COUNTER,
        LEAVING_INSIDE,
        LEAVING_OUTSIDE
    };

    using DoorToggleCb = std::function<void(bool open)>;
    using DepartedCb = std::function<void(CustomerId id)>;

    void init(doriax::Scene* targetScene, AudioManager* audio, DoorToggleCb doorCb, DepartedCb departedCb);
    void spawn(CustomerId customerId, bool eerieAppearance = false);
    void startExit(bool vanishInstant = false);
    void hideItemOnly();
    void update(float dt);

    CustomerId getActiveCustomerId() const { return currentId; }
    bool isAtCounter() const { return phase == WalkPhase::AT_COUNTER; }
    bool isActive() const { return phase != WalkPhase::NONE; }
    void placeEscapeFigureAtStreetlight();

private:
    const char* textureForCustomer(CustomerId id) const;
    const char* itemTextureForCustomer(CustomerId id) const;
    void setSpriteVisible(doriax::Entity e, bool vis);
    void updateAnimation(float dt, bool moving);

    doriax::Scene* scene = nullptr;
    AudioManager* audioMgr = nullptr;
    DoorToggleCb onDoorToggle;
    DepartedCb onDeparted;

    doriax::Entity customerEntity = NULL_ENTITY;
    doriax::Entity itemPropEntity = NULL_ENTITY;

    CustomerId currentId = CustomerId::NONE;
    WalkPhase phase = WalkPhase::NONE;
    float posX = 300.0f;
    float walkSpeed = 88.0f;
    bool facingRight = true;
    bool eerieLook = false;
    bool isStreetlightWaiting = false;

    float animTimer = 0.0f;
    int walkIndex = 0;
    int currentFrame = -1;
};

} // namespace omc
