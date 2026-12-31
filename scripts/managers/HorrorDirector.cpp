#include "HorrorDirector.h"
#include "../core/SceneHelpers.h"
#include "AudioManager.h"
#include "GameSession.h"
#include "Sprite.h"
#include <algorithm>
#include <cmath>

using namespace doriax;

namespace omc {

void HorrorDirector::init(
    Scene* targetScene,
    AudioManager* audio,
    StoreVisualCb lightCb,
    DoorBellCb doorCb,
    RadioCb radioCb,
    PhoneCb phoneCb
) {
    scene = targetScene;
    audioMgr = audio;
    setLightCb = std::move(lightCb);
    setDoorCb = std::move(doorCb);
    setRadioCb = std::move(radioCb);
    setPhoneCb = std::move(phoneCb);

    auto makeShadow = [&](const std::string& name, float x, float y, float z) {
        Entity e = SceneHelpers::createWorldSprite(
            scene, name, "sprites/characters/mysterious_man_sheet.png",
            x, y, z, 48, 72, PivotPreset::BOTTOM_CENTER, true, false);
        Sprite spr(scene, e);
        SceneHelpers::configureCharacterFrames(spr);
        spr.setFrame(7); // Shadowy eyes
        spr.setVisible(false);
        return e;
    };

    windowSilhouetteEntity = makeShadow("ShadowOutsideWindow", 770.0f, WorldConst::EXTERIOR_GROUND_Y, -3.4f);
    aisleSilhouetteEntity  = makeShadow("ShadowBackAisle", 720.0f, WorldConst::FLOOR_TOP_Y, -1.0f);
}

void HorrorDirector::triggerLightFlicker(float duration) {
    flickerTimer = std::max(flickerTimer, duration);
    if (audioMgr) {
        audioMgr->playLightFlicker();
    }
}

void HorrorDirector::triggerRadioCutout() {
    auto& session = GameSession::instance();
    if (!session.radioDisabledByHorror) {
        session.radioDisabledByHorror = true;
        if (setRadioCb) setRadioCb(false);
        if (audioMgr) audioMgr->playHorrorSting();
    }
}

void HorrorDirector::restoreRadio() {
    GameSession::instance().radioDisabledByHorror = false;
    if (setRadioCb) setRadioCb(true);
}

void HorrorDirector::triggerPhantomDoor() {
    phantomDoorTimer = 2.6f;
    if (setDoorCb) setDoorCb(true);
    if (audioMgr) audioMgr->playDoorOpen();
}

void HorrorDirector::triggerSilentPhone(bool active) {
    GameSession::instance().phoneRinging = active;
    if (setPhoneCb) setPhoneCb(active);
    if (audioMgr) {
        audioMgr->playPhoneRingLoop(active);
    }
}

void HorrorDirector::triggerStorageVoice() {
    if (audioMgr) {
        audioMgr->playStorageVoice();
    }
}

void HorrorDirector::setMysteriousSilhouette(bool outsideWindow, bool backAisle) {
    auto& session = GameSession::instance();
    session.mysteriousSilhouetteWindow = outsideWindow;
    session.mysteriousSilhouetteAisle = backAisle;

    if (scene && scene->isEntityCreated(windowSilhouetteEntity)) {
        Object(scene, windowSilhouetteEntity).setVisible(outsideWindow);
    }
    if (scene && scene->isEntityCreated(aisleSilhouetteEntity)) {
        Object(scene, aisleSilhouetteEntity).setVisible(backAisle);
    }
    if ((outsideWindow || backAisle) && audioMgr) {
        audioMgr->playHorrorSting();
    }
}

void HorrorDirector::applyMorningSunrise() {
    morningApplied = true;
    flickerTimer = 0.0f;
    setMysteriousSilhouette(false, false);
    triggerSilentPhone(false);

    if (scene) {
        scene->setBackgroundColor(0.28f, 0.34f, 0.45f, 1.0f);
        scene->setAmbientLight2D(0.62f, Vector3(0.98f, 0.88f, 0.72f));
    }
    if (setLightCb) {
        for (int i = 0; i <= 6; ++i) {
            setLightCb(i, 1.15f, 1.0f, 0.92f, 0.76f);
        }
    }
    if (audioMgr) {
        audioMgr->switchMorningAmbience(true);
    }
}

void HorrorDirector::applyTensionLighting() {
    if (!scene || morningApplied) return;

    const auto& session = GameSession::instance();
    const float h = std::clamp(session.horrorLevel, 0.0f, 1.0f);

    // Subtle shift from clean convenience store fluorescents to cold sickly late-night dread
    const float amb = 0.18f - h * 0.08f;
    scene->setAmbientLight2D(amb, Vector3(0.20f - h * 0.05f, 0.27f - h * 0.03f, 0.38f - h * 0.06f));

    if (!setLightCb) return;

    float flickerMult = 1.0f;
    if (flickerTimer > 0.0f) {
        const float wave = std::sin(ambientPulseTimer * 48.0f) * std::cos(ambientPulseTimer * 31.0f);
        flickerMult = (wave > 0.1f) ? 0.18f : 1.10f;
    }

    const float aisleBase = session.lightsOutTension ? 0.42f : 1.05f;
    setLightCb(1, (0.95f - h * 0.20f) * flickerMult, 0.48f, 0.88f, 0.92f);
    setLightCb(2, aisleBase * flickerMult, 0.84f - h * 0.15f, 0.93f - h * 0.10f, 0.88f);
    setLightCb(4, (1.15f - h * 0.15f) * (flickerTimer > 0.5f ? flickerMult : 1.0f),
               0.92f - h * 0.12f, 0.94f - h * 0.14f, 0.84f);
    setLightCb(5, 0.85f * (flickerTimer > 0.3f ? flickerMult : 1.0f), 0.78f, 0.86f, 0.76f);
}

void HorrorDirector::update(float dt, float playerX) {
    if (!scene || morningApplied) {
        return;
    }

    ambientPulseTimer += dt;
    auto& session = GameSession::instance();

    if (flickerTimer > 0.0f) {
        flickerTimer -= dt;
        if (flickerTimer < 0.0f) flickerTimer = 0.0f;
    }

    if (phantomDoorTimer > 0.0f) {
        phantomDoorTimer -= dt;
        if (phantomDoorTimer <= 0.0f) {
            phantomDoorTimer = 0.0f;
            if (setDoorCb) setDoorCb(false);
            if (audioMgr) audioMgr->playDoorClose();
        }
    }

    // Disappear window silhouette if player approaches window closely
    if (session.mysteriousSilhouetteWindow && playerX < 845.0f) {
        setMysteriousSilhouette(false, session.mysteriousSilhouetteAisle);
    }
    // Disappear back-aisle silhouette if player walks left toward aisles
    if (session.mysteriousSilhouetteAisle && playerX < 920.0f) {
        setMysteriousSilhouette(session.mysteriousSilhouetteWindow, false);
    }

    applyTensionLighting();
}

} // namespace omc
