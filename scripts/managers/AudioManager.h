#pragma once

#include "Doriax.h"
#include <string>

namespace omc {

class AudioManager {
public:
    void init(doriax::Scene* scene);
    void update(float playerX, float dt);

    void playDoorOpen();
    void playDoorClose();
    void playRegisterBeep();
    void playPhoneRingLoop(bool active);
    void playPhoneStatic();
    void playUnlockDoor();
    void playLightFlicker();
    void playStorageVoice();
    void playHorrorSting();
    void playUiClick();
    void playPaperRustle();
    void switchMorningAmbience(bool active);
    void applyVolumesNow();

private:
    void playOneShot(doriax::Entity ent, float baseVol, bool isMusic = false);

    doriax::Scene* scene = nullptr;
    bool initialized = false;

    // Looping ambient
    doriax::Entity rainLoop      = NULL_ENTITY;
    doriax::Entity fridgeLoop    = NULL_ENTITY;
    doriax::Entity buzzLoop      = NULL_ENTITY;
    doriax::Entity radioMusic    = NULL_ENTITY;
    doriax::Entity radioStatic   = NULL_ENTITY;
    doriax::Entity horrorDrone   = NULL_ENTITY;
    doriax::Entity phoneRingLoop = NULL_ENTITY;
    doriax::Entity morningLoop   = NULL_ENTITY;

    // One-shots
    doriax::Entity sfxDoorOpen     = NULL_ENTITY;
    doriax::Entity sfxDoorClose    = NULL_ENTITY;
    doriax::Entity sfxRegister     = NULL_ENTITY;
    doriax::Entity sfxPhoneStatic  = NULL_ENTITY;
    doriax::Entity sfxUnlock       = NULL_ENTITY;
    doriax::Entity sfxFlicker      = NULL_ENTITY;
    doriax::Entity sfxStorageVoice = NULL_ENTITY;
    doriax::Entity sfxHorrorSting  = NULL_ENTITY;
    doriax::Entity sfxUiClick      = NULL_ENTITY;
    doriax::Entity sfxPaper        = NULL_ENTITY;
};

} // namespace omc
