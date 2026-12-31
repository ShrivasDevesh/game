#pragma once

#include "../core/GameTypes.h"
#include <functional>
#include <string>

namespace omc {

class AudioManager;
class InventoryManager;
class DialogueManager;
class CustomerManager;
class HorrorDirector;
class UIManager;

class StoryManager {
public:
    using DoorOpenCb = std::function<void(bool open)>;
    using MonitorAnomalyCb = std::function<void(bool anomaly)>;

    void init(
        AudioManager* audio,
        InventoryManager* inventory,
        DialogueManager* dialogue,
        CustomerManager* customers,
        HorrorDirector* horror,
        UIManager* ui,
        DoorOpenCb storageDoorCb,
        MonitorAnomalyCb monitorAnomalyCb
    );

    void onSceneReady();
    void update(float dt, float playerX);

    void handleInteract(InteractableId id, float playerX);
    void handleDialogueAction(const std::string& actionTag);
    void onCustomerDeparted(CustomerId id);
    void onCctvClosed();

private:
    void saveCheckpoint(float playerX);
    void advanceChapter(int newChapter, int clockMinutes, const std::string& objective);
    void triggerEnding(EndingType ending);
    void scheduleAction(float delaySec, int actionCode);

    AudioManager* audioMgr = nullptr;
    InventoryManager* invMgr = nullptr;
    DialogueManager* dlgMgr = nullptr;
    CustomerManager* custMgr = nullptr;
    HorrorDirector* horrorDir = nullptr;
    UIManager* uiMgr = nullptr;
    DoorOpenCb onStorageDoor;
    MonitorAnomalyCb onMonitorAnomaly;

    float pendingTimer = -1.0f;
    int pendingCode = 0;
    float currentPlayerX = WorldConst::PLAYER_SPAWN_X;
    bool endingTriggered = false;
};

} // namespace omc
