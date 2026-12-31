#pragma once

#include "../core/GameTypes.h"
#include <functional>
#include <string>

namespace omc {

class UIManager;
class AudioManager;

class DialogueManager {
public:
    using ActionCallback = std::function<void(const std::string& actionTag)>;

    void init(UIManager* ui, AudioManager* audio, ActionCallback onAction);

    bool startNode(const std::string& nodeId);
    void update(float dt);
    void advance();
    void chooseOption(int choiceIndex);
    void forceClose();

    bool isActive() const { return active; }
    bool hasChoicesReady() const;
    const DialogueLine* getCurrentLine() const;
    const DialogueNode* getCurrentNode() const { return currentNode; }
    int getVisibleCharCount() const { return static_cast<int>(revealedChars); }
    bool isLineFullyRevealed() const;
    int getSelectedChoice() const { return selectedChoice; }
    void moveSelection(int delta);

private:
    void finishNode();

    UIManager* uiMgr = nullptr;
    AudioManager* audioMgr = nullptr;
    ActionCallback actionCb;

    bool active = false;
    const DialogueNode* currentNode = nullptr;
    size_t lineIndex = 0;
    float revealedChars = 0.0f;
    float textSpeed = 48.0f; // chars/sec
    int selectedChoice = 0;
};

} // namespace omc
