#include "AudioManager.h"
#include "../core/SceneHelpers.h"
#include "GameSession.h"
#include "Sound.h"
#include "AudioSystem.h"
#include <algorithm>
#include <cmath>

using namespace doriax;

namespace omc {

void AudioManager::init(Scene* targetScene) {
    if (initialized || !targetScene) {
        return;
    }
    scene = targetScene;
    initialized = true;

    const auto& cfg = GameSession::instance().settings;
    AudioSystem::setGlobalVolume(cfg.masterVolume);

    rainLoop      = SceneHelpers::createSoundEntity(scene, "AudioRain", "audio/rain_loop.wav", true, 0.35f * cfg.sfxVolume);
    fridgeLoop    = SceneHelpers::createSoundEntity(scene, "AudioFridge", "audio/fridge_hum.wav", true, 0.25f * cfg.sfxVolume);
    buzzLoop      = SceneHelpers::createSoundEntity(scene, "AudioBuzz", "audio/fluorescent_buzz.wav", true, 0.16f * cfg.sfxVolume);
    radioMusic    = SceneHelpers::createSoundEntity(scene, "AudioRadioMusic", "audio/radio_music.wav", true, 0.32f * cfg.musicVolume);
    radioStatic   = SceneHelpers::createSoundEntity(scene, "AudioRadioStatic", "audio/radio_static.wav", true, 0.0f);
    horrorDrone   = SceneHelpers::createSoundEntity(scene, "AudioDrone", "audio/horror_drone.wav", true, 0.0f);
    phoneRingLoop = SceneHelpers::createSoundEntity(scene, "AudioPhoneRing", "audio/phone_ring.wav", true, 0.0f);
    morningLoop   = SceneHelpers::createSoundEntity(scene, "AudioMorning", "audio/morning_ambience.wav", true, 0.0f);

    sfxDoorOpen     = SceneHelpers::createSoundEntity(scene, "SfxDoorOpen", "audio/door_open.wav", false, 0.75f);
    sfxDoorClose    = SceneHelpers::createSoundEntity(scene, "SfxDoorClose", "audio/door_close.wav", false, 0.65f);
    sfxRegister     = SceneHelpers::createSoundEntity(scene, "SfxRegister", "audio/register_beep.wav", false, 0.75f);
    sfxPhoneStatic  = SceneHelpers::createSoundEntity(scene, "SfxPhoneStatic", "audio/phone_static.wav", false, 0.70f);
    sfxUnlock       = SceneHelpers::createSoundEntity(scene, "SfxUnlock", "audio/unlock_door.wav", false, 0.80f);
    sfxFlicker      = SceneHelpers::createSoundEntity(scene, "SfxFlicker", "audio/light_flicker.wav", false, 0.65f);
    sfxStorageVoice = SceneHelpers::createSoundEntity(scene, "SfxStorageVoice", "audio/storage_voice.wav", false, 0.78f);
    sfxHorrorSting  = SceneHelpers::createSoundEntity(scene, "SfxHorrorSting", "audio/horror_sting.wav", false, 0.65f);
    sfxUiClick      = SceneHelpers::createSoundEntity(scene, "SfxUiClick", "audio/ui_click.wav", false, 0.60f);
    sfxPaper        = SceneHelpers::createSoundEntity(scene, "SfxPaper", "audio/paper_rustle.wav", false, 0.70f);

    if (scene->isEntityCreated(rainLoop))    Sound(scene, rainLoop).play();
    if (scene->isEntityCreated(fridgeLoop))  Sound(scene, fridgeLoop).play();
    if (scene->isEntityCreated(buzzLoop))    Sound(scene, buzzLoop).play();
    if (scene->isEntityCreated(radioMusic))  Sound(scene, radioMusic).play();
    if (scene->isEntityCreated(radioStatic)) Sound(scene, radioStatic).play();
    if (scene->isEntityCreated(horrorDrone)) Sound(scene, horrorDrone).play();
}

void AudioManager::update(float playerX, float dt) {
    (void)dt;
    if (!initialized || !scene) {
        return;
    }

    const auto& session = GameSession::instance();
    const auto& cfg = session.settings;
    AudioSystem::setGlobalVolume(cfg.masterVolume);

    auto prox = [](float x, float srcX, float maxDist) {
        const float d = std::abs(x - srcX);
        if (d >= maxDist) return 0.0f;
        return 1.0f - (d / maxDist);
    };

    const bool morningMode = (session.activeEnding == EndingType::CONFESSION);

    if (scene->isEntityCreated(rainLoop)) {
        float rainVol = morningMode ? 0.04f : ((playerX < 620.0f) ? 0.66f : 0.28f);
        Sound(scene, rainLoop).setVolume(rainVol * cfg.sfxVolume);
    }
    if (scene->isEntityCreated(fridgeLoop)) {
        float v = (0.04f + 0.30f * prox(playerX, 1005.0f, 380.0f)) * cfg.sfxVolume;
        Sound(scene, fridgeLoop).setVolume(v);
    }
    if (scene->isEntityCreated(buzzLoop)) {
        float v = (session.lightsOutTension || morningMode) ? 0.03f : 0.16f;
        Sound(scene, buzzLoop).setVolume(v * cfg.sfxVolume);
    }
    if (scene->isEntityCreated(radioMusic)) {
        float radioProx = prox(playerX, 1218.0f, 440.0f);
        float v = (session.radioDisabledByHorror || morningMode)
                      ? 0.0f
                      : (0.07f + 0.35f * radioProx) * cfg.musicVolume;
        Sound(scene, radioMusic).setVolume(v);
    }
    if (scene->isEntityCreated(radioStatic)) {
        float radioProx = prox(playerX, 1218.0f, 440.0f);
        float v = (session.radioDisabledByHorror && !morningMode)
                      ? (0.10f + 0.34f * radioProx) * cfg.sfxVolume
                      : 0.0f;
        Sound(scene, radioStatic).setVolume(v);
    }
    if (scene->isEntityCreated(horrorDrone)) {
        float v = morningMode ? 0.0f : std::clamp(session.horrorLevel * 0.44f, 0.0f, 0.44f) * cfg.musicVolume;
        Sound(scene, horrorDrone).setVolume(v);
    }
}

void AudioManager::applyVolumesNow() {
    AudioSystem::setGlobalVolume(GameSession::instance().settings.masterVolume);
}

void AudioManager::playOneShot(Entity ent, float baseVol, bool isMusic) {
    if (!initialized || !scene || ent == NULL_ENTITY || !scene->isEntityCreated(ent)) {
        return;
    }
    const auto& cfg = GameSession::instance().settings;
    Sound snd(scene, ent);
    snd.setVolume(baseVol * (isMusic ? cfg.musicVolume : cfg.sfxVolume));
    snd.play();
}

void AudioManager::playDoorOpen()    { playOneShot(sfxDoorOpen, 0.72f); }
void AudioManager::playDoorClose()   { playOneShot(sfxDoorClose, 0.62f); }
void AudioManager::playRegisterBeep(){ playOneShot(sfxRegister, 0.75f); }
void AudioManager::playPhoneStatic() { playOneShot(sfxPhoneStatic, 0.70f); }
void AudioManager::playUnlockDoor()  { playOneShot(sfxUnlock, 0.78f); }
void AudioManager::playLightFlicker(){ playOneShot(sfxFlicker, 0.62f); }
void AudioManager::playStorageVoice(){ playOneShot(sfxStorageVoice, 0.75f); }
void AudioManager::playHorrorSting() { playOneShot(sfxHorrorSting, 0.62f); }
void AudioManager::playUiClick()     { playOneShot(sfxUiClick, 0.55f); }
void AudioManager::playPaperRustle() { playOneShot(sfxPaper, 0.68f); }

void AudioManager::playPhoneRingLoop(bool active) {
    if (!initialized || !scene || !scene->isEntityCreated(phoneRingLoop)) {
        return;
    }
    Sound snd(scene, phoneRingLoop);
    if (active) {
        snd.setVolume(0.58f * GameSession::instance().settings.sfxVolume);
        snd.play();
    } else {
        snd.stop();
    }
}

void AudioManager::switchMorningAmbience(bool active) {
    if (!initialized || !scene || !scene->isEntityCreated(morningLoop)) {
        return;
    }
    Sound snd(scene, morningLoop);
    if (active) {
        snd.setVolume(0.45f * GameSession::instance().settings.musicVolume);
        snd.play();
    } else {
        snd.stop();
    }
}

} // namespace omc
