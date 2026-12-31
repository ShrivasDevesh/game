#pragma once

#include "../core/GameTypes.h"
#include "Doriax.h"
#include <string>

namespace omc {

class InteractableObject {
public:
    InteractableObject() = default;
    InteractableObject(
        InteractableId id,
        const std::string& name,
        float x,
        float promptY,
        float radius = 44.0f,
        doriax::Entity visualEntity = NULL_ENTITY
    );

    InteractableId getId() const { return id; }
    const std::string& getName() const { return name; }
    float getX() const { return posX; }
    float getPromptY() const { return promptY; }
    float getRadius() const { return radius; }
    doriax::Entity getVisualEntity() const { return visualEntity; }

    void setVisualEntity(doriax::Entity ent) { visualEntity = ent; }

private:
    InteractableId id = InteractableId::NONE;
    std::string name;
    float posX = 0.0f;
    float promptY = 140.0f;
    float radius = 44.0f;
    doriax::Entity visualEntity = NULL_ENTITY;
};

} // namespace omc
