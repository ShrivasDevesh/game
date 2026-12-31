#include "StoryManager.h"
#include "GameSession.h"
#include "SaveLoadManager.h"
#include "AudioManager.h"
#include "InventoryManager.h"
#include "DialogueManager.h"
#include "CustomerManager.h"
#include "HorrorDirector.h"
#include "UIManager.h"
#include <algorithm>

namespace omc {

namespace PendingAction {
    constexpr int NONE           = 0;
    constexpr int INTRO_MONOLOG  = 1;
    constexpr int SPAWN_TAXI     = 2;
    constexpr int SPAWN_MYSTERY1 = 3;
    constexpr int SPAWN_STUDENT  = 4;
    constexpr int SPAWN_MYSTERY2 = 5;
    constexpr int SPAWN_ELDERLY  = 6;
    constexpr int SPAWN_MYSTERY3 = 7;
    constexpr int SPAWN_FINAL    = 8;
}

void StoryManager::init(
    AudioManager* audio,
    InventoryManager* inventory,
    DialogueManager* dialogue,
    CustomerManager* customers,
    HorrorDirector* horror,
    UIManager* ui,
    DoorOpenCb storageDoorCb,
    MonitorAnomalyCb monitorAnomalyCb
) {
    audioMgr = audio;
    invMgr = inventory;
    dlgMgr = dialogue;
    custMgr = customers;
    horrorDir = horror;
    uiMgr = ui;
    onStorageDoor = std::move(storageDoorCb);
    onMonitorAnomaly = std::move(monitorAnomalyCb);
    endingTriggered = false;
    pendingTimer = -1.0f;
    pendingCode = PendingAction::NONE;
}

void StoryManager::onSceneReady() {
    auto& session = GameSession::instance();
    currentPlayerX = session.spawnPlayerX;

    if (onMonitorAnomaly) {
        onMonitorAnomaly(session.chapter >= 4 || session.cctvCheckedMissing);
    }
    if (session.radioDisabledByHorror && horrorDir) {
        horrorDir->triggerRadioCutout();
    }
    if (session.storageUnlocked && onStorageDoor) {
        onStorageDoor(true);
    }

    // Resume / initial chapter trigger routing
    if (session.chapter == 1 && !session.checklistInspected && session.stepInChapter == 0) {
        scheduleAction(0.75f, PendingAction::INTRO_MONOLOG);
    } else if (session.chapter == 1 && session.coolerChecked && !custMgr->isCustomerActive()) {
        scheduleAction(1.2f, PendingAction::SPAWN_TAXI);
    } else if (session.chapter == 2 && session.stepInChapter == 0 && !custMgr->isCustomerActive()) {
        scheduleAction(1.5f, PendingAction::SPAWN_MYSTERY1);
    } else if (session.chapter == 2 && session.stepInChapter >= 1 && !custMgr->isCustomerActive()) {
        scheduleAction(1.5f, PendingAction::SPAWN_STUDENT);
    } else if (session.chapter == 3 && session.stepInChapter == 0 && !custMgr->isCustomerActive()) {
        scheduleAction(1.5f, PendingAction::SPAWN_MYSTERY2);
    } else if (session.chapter == 3 && session.stepInChapter >= 1 && !custMgr->isCustomerActive()) {
        scheduleAction(1.5f, PendingAction::SPAWN_ELDERLY);
    } else if (session.chapter == 4 && session.stepInChapter == 0 && !custMgr->isCustomerActive()) {
        scheduleAction(1.5f, PendingAction::SPAWN_MYSTERY3);
    } else if (session.chapter == 6 && !session.finalConfrontationReady && !custMgr->isCustomerActive()) {
        scheduleAction(1.5f, PendingAction::SPAWN_FINAL);
    }
}

void StoryManager::scheduleAction(float delaySec, int actionCode) {
    pendingTimer = delaySec;
    pendingCode = actionCode;
}

void StoryManager::update(float dt, float playerX) {
    currentPlayerX = playerX;
    auto& session = GameSession::instance();

    if (session.toastTimer > 0.0f) {
        session.toastTimer -= dt;
        if (session.toastTimer <= 0.0f) {
            session.lastToastText.clear();
        }
    }

    // Check Ending C: Alex fled outside into pouring rain toward streetlight
    if (!endingTriggered && session.canEscapeThroughDoor &&
        session.activeModal == GameModal::NONE &&
        playerX < WorldConst::STREETLIGHT_X + 75.0f) {
        session.storeExitedForEscape = true;
        triggerEnding(EndingType::ESCAPE);
        return;
    }

    if (pendingTimer > 0.0f && session.activeModal == GameModal::NONE) {
        pendingTimer -= dt;
        if (pendingTimer <= 0.0f) {
            const int code = pendingCode;
            pendingCode = PendingAction::NONE;
            pendingTimer = -1.0f;

            switch (code) {
                case PendingAction::INTRO_MONOLOG:
                    dlgMgr->startNode("shift_intro");
                    break;
                case PendingAction::SPAWN_TAXI:
                    session.clockMinutesFrom23 = 18; // 11:18 PM
                    custMgr->spawnCustomer(CustomerId::TAXI_DRIVER, false);
                    break;
                case PendingAction::SPAWN_MYSTERY1:
                    if (horrorDir) horrorDir->triggerLightFlicker(1.4f);
                    session.clockMinutesFrom23 = 60; // 12:00 AM
                    custMgr->spawnCustomer(CustomerId::MYSTERIOUS_MAN, false);
                    break;
                case PendingAction::SPAWN_STUDENT:
                    session.clockMinutesFrom23 = 100; // 12:40 AM
                    custMgr->spawnCustomer(CustomerId::STUDENT, false);
                    break;
                case PendingAction::SPAWN_MYSTERY2:
                    if (horrorDir) horrorDir->triggerRadioCutout();
                    session.clockMinutesFrom23 = 150; // 1:30 AM
                    custMgr->spawnCustomer(CustomerId::MYSTERIOUS_MAN, true);
                    break;
                case PendingAction::SPAWN_ELDERLY:
                    session.clockMinutesFrom23 = 190; // 2:10 AM
                    custMgr->spawnCustomer(CustomerId::ELDERLY_WOMAN, false);
                    break;
                case PendingAction::SPAWN_MYSTERY3:
                    if (horrorDir) horrorDir->triggerPhantomDoor();
                    session.clockMinutesFrom23 = 240; // 3:00 AM
                    custMgr->spawnCustomer(CustomerId::MYSTERIOUS_MAN, true);
                    break;
                case PendingAction::SPAWN_FINAL:
                    if (horrorDir) horrorDir->triggerLightFlicker(2.2f);
                    session.clockMinutesFrom23 = 410; // 5:50 AM
                    custMgr->spawnCustomer(CustomerId::MYSTERIOUS_MAN, true);
                    break;
                default:
                    break;
            }
        }
    }
}

void StoryManager::handleInteract(InteractableId id, float playerX) {
    currentPlayerX = playerX;
    auto& session = GameSession::instance();
    if (session.activeModal != GameModal::NONE || endingTriggered) {
        return;
    }

    switch (id) {
        case InteractableId::CASH_REGISTER:
        case InteractableId::COUNTER_SPOT: {
            if (session.customerAtCounter) {
                switch (custMgr->getActiveCustomerId()) {
                    case CustomerId::TAXI_DRIVER:    dlgMgr->startNode("cust_taxi_counter"); break;
                    case CustomerId::STUDENT:        dlgMgr->startNode("cust_student_counter"); break;
                    case CustomerId::ELDERLY_WOMAN:  dlgMgr->startNode("cust_elderly_counter"); break;
                    case CustomerId::MYSTERIOUS_MAN:
                        if (session.chapter == 2) dlgMgr->startNode("mystery_visit_1");
                        else if (session.chapter == 3) dlgMgr->startNode("mystery_visit_2");
                        else if (session.chapter == 4) dlgMgr->startNode("mystery_visit_3");
                        else dlgMgr->startNode("mystery_visit_final");
                        break;
                    default: break;
                }
            } else {
                dlgMgr->startNode("prop_register_idle");
            }
            break;
        }
        case InteractableId::CORKBOARD: {
            if (!session.checklistInspected) {
                dlgMgr->startNode("corkboard_ch1");
            } else {
                dlgMgr->startNode("corkboard_repeat");
            }
            break;
        }
        case InteractableId::DRINK_COOLER: {
            if (session.chapter == 1 && session.checklistInspected && !session.coolerChecked) {
                dlgMgr->startNode("cooler_ch1_check");
            } else {
                dlgMgr->startNode("cooler_repeat");
            }
            break;
        }
        case InteractableId::SNACK_SHELF: {
            dlgMgr->startNode(session.chapter >= 4 ? "prop_snack_late" : "prop_snack_early");
            break;
        }
        case InteractableId::GOODS_SHELF: {
            dlgMgr->startNode(session.chapter >= 4 ? "prop_goods_late" : "prop_goods_early");
            break;
        }
        case InteractableId::RADIO: {
            if (session.radioDisabledByHorror) {
                dlgMgr->startNode("prop_radio_static");
            } else {
                dlgMgr->startNode("prop_radio_on");
            }
            break;
        }
        case InteractableId::TELEPHONE: {
            if (session.phoneRinging) {
                if (audioMgr) audioMgr->playPhoneStatic();
                dlgMgr->startNode("prop_phone_silent");
            } else {
                dlgMgr->startNode("prop_phone_idle");
            }
            break;
        }
        case InteractableId::SECURITY_MON: {
            if (uiMgr) {
                if (audioMgr) audioMgr->playUiClick();
                uiMgr->openModal(GameModal::CCTV);
            }
            break;
        }
        case InteractableId::WALL_CLOCK: {
            dlgMgr->startNode("prop_clock_inspect");
            break;
        }
        case InteractableId::EMPLOYEE_LOCKER: {
            if (session.chapter >= 4 && session.cctvCheckedMissing && !invMgr->hasClue(ClueId::STORAGE_KEY)) {
                dlgMgr->startNode("locker_find_key");
            } else {
                dlgMgr->startNode("locker_empty");
            }
            break;
        }
        case InteractableId::STORAGE_DOOR: {
            if (!session.storageUnlocked) {
                if (invMgr->hasClue(ClueId::STORAGE_KEY)) {
                    dlgMgr->startNode("storage_door_unlock");
                } else {
                    dlgMgr->startNode("storage_door_locked");
                }
            }
            break;
        }
        case InteractableId::NEWSPAPER_CRATE: {
            if (!session.newspaperFound) {
                dlgMgr->startNode("crate_newspaper_find");
            }
            break;
        }
        case InteractableId::STORAGE_RACK: {
            if (session.newspaperFound && !session.photoFound) {
                dlgMgr->startNode("rack_photo_find");
            }
            break;
        }
        case InteractableId::FRONT_DOOR: {
            if (session.chapter == 6 && session.canEscapeThroughDoor && !session.finalConfrontationReady) {
                dlgMgr->startNode("front_door_ch6_escape");
            } else {
                dlgMgr->startNode("prop_door_locked");
            }
            break;
        }
        default:
            break;
    }
}

void StoryManager::handleDialogueAction(const std::string& actionTag) {
    auto& session = GameSession::instance();

    if (actionTag == "ACTION_CHECKLIST_READ") {
        session.checklistInspected = true;
        invMgr->collectClue(ClueId::SHIFT_CHECKLIST);
        session.objectiveText = "Check the drink cooler in the shopping aisle";
        saveCheckpoint(currentPlayerX);
    } else if (actionTag == "ACTION_COOLER_CHECKED") {
        session.coolerChecked = true;
        session.objectiveText = "Return to the counter -- someone just pulled up outside";
        scheduleAction(2.0f, PendingAction::SPAWN_TAXI);
    } else if (actionTag == "ACTION_COMPLETE_CUSTOMER_SALE") {
        custMgr->completeTransaction(false);
    } else if (actionTag == "ACTION_COMPLETE_MYSTERY_1") {
        invMgr->collectClue(ClueId::WATER_RECEIPT);
        custMgr->completeTransaction(false);
    } else if (actionTag == "ACTION_COMPLETE_MYSTERY_2") {
        custMgr->completeTransaction(false);
    } else if (actionTag == "ACTION_COMPLETE_MYSTERY_3") {
        if (onMonitorAnomaly) onMonitorAnomaly(true);
        custMgr->completeTransaction(false);
        if (horrorDir) horrorDir->triggerSilentPhone(true);
    } else if (actionTag == "ACTION_ANSWERED_SILENT_PHONE") {
        if (horrorDir) horrorDir->triggerSilentPhone(false);
    } else if (actionTag == "ACTION_CCTV_MISSING_CONFIRMED") {
        session.cctvCheckedMissing = true;
        invMgr->collectClue(ClueId::CCTV_TIMECARD);
        if (horrorDir) horrorDir->triggerStorageVoice();
        session.objectiveText = "Search the employee locker for the backroom key";
        saveCheckpoint(currentPlayerX);
    } else if (actionTag == "ACTION_FOUND_STORAGE_KEY") {
        invMgr->collectClue(ClueId::STORAGE_KEY);
        session.objectiveText = "Unlock the steel storage door in the back area";
    } else if (actionTag == "ACTION_UNLOCK_STORAGE") {
        session.storageUnlocked = true;
        if (audioMgr) audioMgr->playUnlockDoor();
        if (onStorageDoor) onStorageDoor(true);
        if (horrorDir) horrorDir->setMysteriousSilhouette(false, true);
        advanceChapter(5, 270, "Investigate the crate inside the dark storage room");
        saveCheckpoint(currentPlayerX);
    } else if (actionTag == "ACTION_FOUND_NEWSPAPER") {
        session.newspaperFound = true;
        invMgr->collectClue(ClueId::NEWSPAPER_CLIP);
        session.objectiveText = "Inspect the dusty shelf rack at the back of storage";
    } else if (actionTag == "ACTION_FOUND_PHOTO") {
        session.photoFound = true;
        invMgr->collectClue(ClueId::OLD_STAFF_PHOTO);
        session.lightsOutTension = true;
        advanceChapter(6, 350, "Face the final customer at the counter (or flee through the door)");
        session.canEscapeThroughDoor = true;
        saveCheckpoint(currentPlayerX);
        scheduleAction(2.5f, PendingAction::SPAWN_FINAL);
    } else if (actionTag == "ACTION_ALLOW_ESCAPE_RUN") {
        if (audioMgr) audioMgr->playDoorOpen();
        session.canEscapeThroughDoor = true;
        session.objectiveText = "Run outside down the dark street!";
        custMgr->spawnStreetlightWaiter();
    } else if (actionTag == "ACTION_PREPARE_ENDING_A") {
        session.canEscapeThroughDoor = false;
        session.finalConfrontationReady = true;
    } else if (actionTag == "ACTION_TRIGGER_ENDING_A") {
        custMgr->completeTransaction(true);
        triggerEnding(EndingType::CONFESSION);
    } else if (actionTag == "ACTION_PREPARE_ENDING_B") {
        session.canEscapeThroughDoor = false;
        session.finalConfrontationReady = true;
    } else if (actionTag == "ACTION_WAIT_DENIAL_CCTV") {
        custMgr->completeTransaction(true);
        session.clockMinutesFrom23 = 420; // 6:00 AM
        session.objectiveText = "6:00 AM -- Check the security monitor above the counter";
    }
}

void StoryManager::onCustomerDeparted(CustomerId id) {
    auto& session = GameSession::instance();

    if (session.chapter == 1 && id == CustomerId::TAXI_DRIVER) {
        advanceChapter(2, 55, "Wait at the counter until midnight");
        saveCheckpoint(currentPlayerX);
        scheduleAction(2.5f, PendingAction::SPAWN_MYSTERY1);
    } else if (session.chapter == 2 && id == CustomerId::MYSTERIOUS_MAN) {
        session.stepInChapter = 1;
        session.objectiveText = "Serve the late-night customer arriving soon";
        scheduleAction(3.0f, PendingAction::SPAWN_STUDENT);
    } else if (session.chapter == 2 && id == CustomerId::STUDENT) {
        advanceChapter(3, 85, "Keep watch on the store through the small hours");
        saveCheckpoint(currentPlayerX);
        scheduleAction(3.0f, PendingAction::SPAWN_MYSTERY2);
    } else if (session.chapter == 3 && id == CustomerId::MYSTERIOUS_MAN) {
        session.stepInChapter = 1;
        if (horrorDir) horrorDir->setMysteriousSilhouette(true, false);
        session.objectiveText = "Wait by the counter -- another customer is approaching";
        scheduleAction(3.5f, PendingAction::SPAWN_ELDERLY);
    } else if (session.chapter == 3 && id == CustomerId::ELDERLY_WOMAN) {
        advanceChapter(4, 175, "Watch the door -- the wind keeps rattling the glass");
        saveCheckpoint(currentPlayerX);
        scheduleAction(3.0f, PendingAction::SPAWN_MYSTERY3);
    } else if (session.chapter == 4 && id == CustomerId::MYSTERIOUS_MAN) {
        session.stepInChapter = 1;
        session.objectiveText = "Inspect the security camera monitor above the counter";
    }
}

void StoryManager::onCctvClosed() {
    auto& session = GameSession::instance();
    if (session.chapter == 4 && !session.cctvCheckedMissing) {
        dlgMgr->startNode("cctv_missing_reaction");
    } else if (session.chapter == 6 && session.finalConfrontationReady && !endingTriggered) {
        triggerEnding(EndingType::DENIAL);
    }
}

void StoryManager::advanceChapter(int newChapter, int clockMinutes, const std::string& objective) {
    auto& session = GameSession::instance();
    session.chapter = newChapter;
    session.stepInChapter = 0;
    session.clockMinutesFrom23 = clockMinutes;
    session.objectiveText = objective;
    session.horrorLevel = std::clamp(static_cast<float>(newChapter - 1) * 0.18f, 0.05f, 1.0f);
}

void StoryManager::saveCheckpoint(float playerX) {
    SaveLoadManager::saveGame(GameSession::instance().snapshotState(playerX));
}

void StoryManager::triggerEnding(EndingType ending) {
    if (endingTriggered) return;
    endingTriggered = true;

    auto& session = GameSession::instance();
    session.activeEnding = ending;
    SaveLoadManager::markEndingUnlocked(ending);
    SaveLoadManager::clearSavedGame();

    if (ending == EndingType::CONFESSION && horrorDir) {
        horrorDir->applyMorningSunrise();
    } else if (audioMgr) {
        audioMgr->playHorrorSting();
    }

    if (uiMgr) {
        uiMgr->openModal(GameModal::ENDING);
    }
}

} // namespace omc
