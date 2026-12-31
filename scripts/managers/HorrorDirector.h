#pragma once

#include "../core/GameTypes.h"
#include "Doriax.h"
#include <functional>

namespace omc {

class AudioManager;

class HorrorDirector {
public:
    using StoreVisualCb = std::function<void(int lightIdx, float intensity, float r, float g, float b)>;
    using DoorBellCb = std::function<void(bool open)>;
    using RadioCb = std::function<void(bool playing)>;
    using PhoneCb = std::function<void(bool ringing)>;

    void init(
        doriax::Scene* targetScene,
        AudioManager* audio,
        StoreVisualCb lightCb,
        DoorBellCb doorCb,
        RadioCb radioCb,
        PhoneCb phoneCb
    );

    void update(float dt, float playerX);

    void triggerLightFlicker(float duration = 1.4f);
    void triggerRadioCutout();
    void restoreRadio();
    void triggerPhantomDoor();
    void triggerSilentPhone(bool active);
    void triggerStorageVoice();
    void setMysteriousSilhouette(bool outsideWindow, bool backAisle);
    void applyMorningSunrise();

private:
    void applyTensionLighting();

    doriax::Scene* scene = nullptr;
    AudioManager* audioMgr = nullptr;
    StoreVisualCb setLightCb;
    DoorBellCb setDoorCb;
    RadioCb setRadioCb;
    PhoneCb setPhoneCb;

    doriax::Entity windowSilhouetteEntity = NULL_ENTITY;
    doriax::Entity aisleSilhouetteEntity  = NULL_ENTITY;

    float flickerTimer = 0.0f;
    float phantomDoorTimer = 0.0f;
    float ambientPulseTimer = 0.0f;
    bool morningApplied = false;
};

} // namespace omc
