#pragma once

#include "../core/GameTypes.h"
#include "Doriax.h"
#include <string>

namespace omc {

class UIManager {
public:
    void init(doriax::Scene* mainScene);

    void openModal(GameModal modal);
    void closeModal();
    void toggleModal(GameModal modal);

    void setPromptText(const std::string& text);
    const std::string& getPromptText() const { return currentPrompt; }
    bool isHudReady() const { return hudVisible; }

private:
    const char* modalSceneName(GameModal modal) const;

    doriax::Scene* storeScene = nullptr;
    bool hudVisible = false;
    std::string currentPrompt;
};

} // namespace omc
