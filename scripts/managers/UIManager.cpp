#include "UIManager.h"
#include "GameSession.h"
#include "SceneManager.h"

using namespace doriax;

namespace omc {

void UIManager::init(Scene* mainScene) {
    storeScene = mainScene;
    GameSession::instance().activeModal = GameModal::NONE;
    currentPrompt.clear();
    if (!hudVisible) {
        // HUD scene (102) is configured startActive: true as a child scene of NightOwlStore,
        // so addChildScene ensures it exists if reopened dynamically
        hudVisible = SceneManager::addChildScene("HUD");
    }
}

const char* UIManager::modalSceneName(GameModal modal) const {
    switch (modal) {
        case GameModal::DIALOGUE:  return "DialogueUI";
        case GameModal::INVENTORY: return "InventoryUI";
        case GameModal::CCTV:      return "SecurityMonitorUI";
        case GameModal::PAUSE:     return "PauseSettingsUI";
        case GameModal::ENDING:    return "EndingUI";
        default:                   return "";
    }
}

void UIManager::openModal(GameModal modal) {
    auto& session = GameSession::instance();
    if (session.activeModal == modal) {
        return;
    }
    if (session.activeModal != GameModal::NONE) {
        const char* prevName = modalSceneName(session.activeModal);
        if (prevName[0] != '\0') {
            SceneManager::removeChildScene(prevName);
        }
    }

    session.activeModal = modal;
    session.modalInputLockUntil = Engine::getSystemTime() + 0.08;
    if (modal != GameModal::NONE) {
        const char* nextName = modalSceneName(modal);
        if (nextName[0] != '\0') {
            SceneManager::addChildScene(nextName);
        }
    }
}

void UIManager::closeModal() {
    auto& session = GameSession::instance();
    if (session.activeModal == GameModal::NONE) {
        return;
    }
    const char* prevName = modalSceneName(session.activeModal);
    if (prevName[0] != '\0') {
        SceneManager::removeChildScene(prevName);
    }
    session.activeModal = GameModal::NONE;
    session.modalInputLockUntil = Engine::getSystemTime() + 0.08;
}

void UIManager::toggleModal(GameModal modal) {
    if (GameSession::instance().activeModal == modal) {
        closeModal();
    } else {
        openModal(modal);
    }
}

void UIManager::setPromptText(const std::string& text) {
    currentPrompt = text;
}

} // namespace omc
