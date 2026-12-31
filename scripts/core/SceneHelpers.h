#pragma once

#include "Doriax.h"
#include "Sprite.h"
#include "Light2D.h"
#include "Sound.h"
#include "texture/Material.h"
#include <string>
#include <vector>
#include <cmath>

namespace omc::SceneHelpers {

inline void applyPixelArtFilter(doriax::Sprite& sprite, bool alphaBlend = false) {
    doriax::Material mat = sprite.getMaterial();
    mat.baseColorTexture.setMinFilter(doriax::TextureFilter::NEAREST);
    mat.baseColorTexture.setMagFilter(doriax::TextureFilter::NEAREST);
    mat.alphaMode = alphaBlend ? doriax::MaterialAlphaMode::BLEND : doriax::MaterialAlphaMode::MASK;
    mat.alphaCutoff = 0.5f;
    sprite.setMaterial(mat);
}

inline doriax::Entity createWorldSprite(
    doriax::Scene* scene,
    const std::string& name,
    const std::string& texturePath,
    float x, float y, float z,
    unsigned int width, unsigned int height,
    doriax::PivotPreset pivot = doriax::PivotPreset::BOTTOM_LEFT,
    bool receiveLights = true,
    bool alphaBlend = false
) {
    doriax::Sprite spr(scene);
    spr.setEntityOwned(false);
    spr.setName(name);
    spr.setTexture(texturePath);
    spr.setSize(width, height);
    spr.setPivotPreset(pivot);
    spr.setPosition(x, y, z);
    spr.setTextureScaleFactor(0.0f);
    spr.setReceiveLights(receiveLights);
    spr.setReceiveShadows(false);
    spr.setCastShadows(false);
    applyPixelArtFilter(spr, alphaBlend);
    return spr.getEntity();
}

// 4x2 frame layout for 192x144 character sprite sheets (48x72 frames)
inline void configureCharacterFrames(doriax::Sprite& spr) {
    const float fw = 48.0f;
    const float fh = 72.0f;
    spr.addFrame(0, "idle0", doriax::Rect(0 * fw, 0,      fw, fh));
    spr.addFrame(1, "idle1", doriax::Rect(1 * fw, 0,      fw, fh));
    spr.addFrame(2, "walk0", doriax::Rect(2 * fw, 0,      fw, fh));
    spr.addFrame(3, "walk1", doriax::Rect(3 * fw, 0,      fw, fh));
    spr.addFrame(4, "walk2", doriax::Rect(0 * fw, fh,     fw, fh));
    spr.addFrame(5, "walk3", doriax::Rect(1 * fw, fh,     fw, fh));
    spr.addFrame(6, "alt0",  doriax::Rect(2 * fw, fh,     fw, fh));
    spr.addFrame(7, "alt1",  doriax::Rect(3 * fw, fh,     fw, fh));
}

inline doriax::Entity createPointLight2D(
    doriax::Scene* scene,
    const std::string& name,
    float x, float y,
    float r, float g, float b,
    float intensity, float range, float falloff = 1.6f
) {
    doriax::Light2D light(scene);
    light.setEntityOwned(false);
    light.setName(name);
    light.setPosition(x, y, 0.0f);
    light.setColor(r, g, b);
    light.setIntensity(intensity);
    light.setRange(range);
    light.setFalloff(falloff);
    light.setHeight(0.0f);
    light.setShadows(false);
    return light.getEntity();
}

inline float roundSnap(float v) {
    return std::round(v);
}

inline doriax::Entity createSoundEntity(
    doriax::Scene* scene,
    const std::string& name,
    const std::string& assetPath,
    bool looping,
    float volume,
    bool spatial3D = false,
    float minDist = 110.0f,
    float maxDist = 560.0f
) {
    doriax::Sound snd(scene, spatial3D);
    snd.setEntityOwned(false);
    snd.setName(name);
    snd.loadSound(assetPath);
    snd.setLooping(looping);
    snd.setVolume(volume);
    if (spatial3D) {
        snd.setAttenuationModel(doriax::SoundAttenuation::LINEAR_DISTANCE);
        snd.setMinMaxDistance(minDist, maxDist);
    }
    return snd.getEntity();
}

} // namespace omc::SceneHelpers
