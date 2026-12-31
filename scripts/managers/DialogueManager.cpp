#include "DialogueManager.h"
#include "../core/StoryData.h"
#include "UIManager.h"
#include "AudioManager.h"
#include "GameSession.h"
#include <algorithm>

namespace omc {

void DialogueManager::init(UIManager* ui, AudioManager* audio, ActionCallback onAction) {
    uiMgr = ui;
    audioMgr = audio;
    actionCb = std::move(onAction);
    active = false;
    currentNode = nullptr;
}

bool DialogueManager::startNode(const std::string& nodeId) {
    const auto& nodes = StoryData::getDialogueNodes();
    auto it = nodes.find(nodeId);
    if (it == nodes.end() || it->second.lines.empty()) {
        return false;
    }

    currentNode = &it->second;
    lineIndex = 0;
    revealedChars = 0.0f;
    selectedChoice = 0;
    active = true;

    if (uiMgr) {
        uiMgr->openModal(GameModal::DIALOGUE);
    }
    return true;
}

void DialogueManager::update(float dt) {
    if (!active || !currentNode || lineIndex >= currentNode->lines.size()) {
        return;
    }
    const size_t fullLen = currentNode->lines[lineIndex].text.size();
    if (revealedChars < static_cast<float>(fullLen)) {
        revealedChars += dt * textSpeed;
        if (revealedChars > static_cast<float>(fullLen)) {
            revealedChars = static_cast<float>(fullLen);
        }
    }
}

bool DialogueManager::isLineFullyRevealed() const {
    if (!currentNode || lineIndex >= currentNode->lines.size()) {
        return true;
    }
    return static_cast<size_t>(revealedChars) >= currentNode->lines[lineIndex].text.size();
}

bool DialogueManager::hasChoicesReady() const {
    if (!active || !currentNode) return false;
    return isLineFullyRevealed() &&
           (lineIndex + 1 >= currentNode->lines.size()) &&
           !currentNode->choices.empty();
}

const DialogueLine* DialogueManager::getCurrentLine() const {
    if (!active || !currentNode || lineIndex >= currentNode->lines.size()) {
        return nullptr;
    }
    return &currentNode->lines[lineIndex];
}

void DialogueManager::moveSelection(int delta) {
    if (!hasChoicesReady() || currentNode->choices.empty()) return;
    const int n = static_cast<int>(currentNode->choices.size());
    selectedChoice = (selectedChoice + delta + n) % n;
    if (audioMgr) audioMgr->playUiClick();
}

void DialogueManager::advance() {
    if (!active || !currentNode) return;

    if (!isLineFullyRevealed()) {
        revealedChars = static_cast<float>(currentNode->lines[lineIndex].text.size());
        return;
    }

    if (lineIndex + 1 < currentNode->lines.size()) {
        ++lineIndex;
        revealedChars = 0.0f;
        if (audioMgr) audioMgr->playUiClick();
        return;
    }

    if (!currentNode->choices.empty()) {
        chooseOption(selectedChoice);
        return;
    }

    finishNode();
}

void DialogueManager::chooseOption(int choiceIndex) {
    if (!active || !currentNode || currentNode->choices.empty()) return;
    if (choiceIndex < 0 || choiceIndex >= static_cast<int>(currentNode->choices.size())) return;

    if (audioMgr) audioMgr->playUiClick();
    const DialogueChoice choice = currentNode->choices[choiceIndex];
    const std::string action = choice.actionTag;
    const std::string nextId = choice.nextNodeId;

    if (!nextId.empty() && startNode(nextId)) {
        if (!action.empty() && actionCb) {
            actionCb(action);
        }
        return;
    }

    forceClose();
    if (!action.empty() && actionCb) {
        actionCb(action);
    }
}

void DialogueManager::finishNode() {
    if (!currentNode) {
        forceClose();
        return;
    }
    const std::string nextId = currentNode->nextNodeId;
    const std::string action = currentNode->onCompleteAction;

    if (!nextId.empty() && startNode(nextId)) {
        if (!action.empty() && actionCb) {
            actionCb(action);
        }
        return;
    }

    forceClose();
    if (!action.empty() && actionCb) {
        actionCb(action);
    }
}

void DialogueManager::forceClose() {
    active = false;
    currentNode = nullptr;
    lineIndex = 0;
    revealedChars = 0.0f;
    if (uiMgr && GameSession::instance().activeModal == GameModal::DIALOGUE) {
        uiMgr->closeModal();
    }
}

} // namespace omc
