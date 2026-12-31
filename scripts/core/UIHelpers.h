#pragma once

#include "Doriax.h"
#include "Image.h"
#include "Button.h"
#include "Text.h"
#include "Panel.h"
#include "component/ButtonComponent.h"
#include <functional>
#include <string>

namespace omc::UIHelpers {

inline doriax::Entity createPanelBox(
    doriax::Scene* scene,
    const std::string& name,
    const std::string& texturePath,
    float x, float y, float w, float h,
    unsigned int patchMargin = 10,
    const doriax::Vector4& tint = doriax::Vector4(1.0f, 1.0f, 1.0f, 1.0f)
) {
    doriax::Image img(scene);
    img.setEntityOwned(false);
    img.setName(name);
    img.setUsingAnchors(false);
    img.setTexture(texturePath);
    img.setPatchMargin(patchMargin);
    img.setPosition(x, y, 0.0f);
    img.setSize(static_cast<unsigned int>(w), static_cast<unsigned int>(h));
    img.setColor(tint);
    return img.getEntity();
}

inline doriax::Entity createTextLabel(
    doriax::Scene* scene,
    const std::string& name,
    const std::string& content,
    const std::string& fontPath,
    unsigned int fontSize,
    float x, float y,
    float maxWidth = 0.0f,
    bool multiline = false,
    const doriax::Vector4& color = doriax::Vector4(0.90f, 0.91f, 0.89f, 1.0f),
    doriax::TextAlign align = doriax::TextAlign::LEFT
) {
    doriax::Text txt(scene);
    txt.setEntityOwned(false);
    txt.setName(name);
    txt.setUsingAnchors(false);
    txt.setFont(fontPath);
    txt.setFontSize(fontSize);
    txt.setColor(color);
    if (maxWidth > 0.0f) {
        txt.setFixedWidth(true);
        txt.setWidth(static_cast<unsigned int>(maxWidth));
    }
    txt.setMultiline(multiline);
    txt.setAlign(align);
    txt.setText(content);
    txt.setPosition(x, y, 0.0f);
    return txt.getEntity();
}

inline doriax::Entity createActionButton(
    doriax::Scene* scene,
    const std::string& name,
    const std::string& label,
    const std::string& fontPath,
    unsigned int fontSize,
    float x, float y, float w, float h,
    const std::string& subTag,
    std::function<void()> onClick
) {
    doriax::Button btn(scene);
    btn.setEntityOwned(false);
    btn.setName(name);
    btn.setUsingAnchors(false);
    btn.setTextureNormal("ui/btn_normal.png");
    btn.setTextureHovered("ui/btn_hovered.png");
    btn.setTexturePressed("ui/btn_pressed.png");
    btn.setTextureDisabled("ui/btn_disabled.png");
    btn.setPatchMargin(10);
    btn.setColorNormal(1.0f, 1.0f, 1.0f, 1.0f);
    btn.setColorHovered(1.0f, 1.0f, 1.0f, 1.0f);
    btn.setColorPressed(0.92f, 0.92f, 0.92f, 1.0f);
    btn.setColorDisabled(0.55f, 0.55f, 0.55f, 0.85f);
    btn.setScaleHovered(1.0f);
    btn.setScalePressed(0.98f);
    btn.setPosition(x, y, 0.0f);
    btn.setSize(static_cast<unsigned int>(w), static_cast<unsigned int>(h));
    btn.setLabel(label);
    btn.setLabelFont(fontPath);
    btn.setLabelFontSize(fontSize);
    btn.setLabelColor(0.91f, 0.92f, 0.88f, 1.0f);

    if (onClick) {
        doriax::ButtonComponent* bc = scene->findComponent<doriax::ButtonComponent>(btn.getEntity());
        if (bc) {
            bc->onPress.add(subTag, std::move(onClick));
        }
    }
    return btn.getEntity();
}

} // namespace omc::UIHelpers
