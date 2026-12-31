#pragma once

#include "../components/InteractableObject.h"
#include "Doriax.h"
#include <vector>
#include <string>

namespace omc {

class StoryManager;
class UIManager;

class InteractionManager {
public:
    void init(doriax::Scene* targetScene, StoryManager* story, UIManager* ui);
    void update(float dt, float playerX);
    void triggerCurrentInteraction(float playerX);

    InteractableId getNearestId() const { return nearestId; }

private:
    std::string buildPromptLabel(InteractableId id) const;
    bool isInteractableEnabled(const InteractableObject& item) const;

    doriax::Scene* scene = nullptr;
    StoryManager* storyMgr = nullptr;
    UIManager* uiMgr = nullptr;

    std::vector<InteractableObject> items;
    doriax::Entity promptBadgeEntity = NULL_ENTITY;
    InteractableId nearestId = InteractableId::NONE;
    float bobTimer = 0.0f;
};

} // namespace omc
