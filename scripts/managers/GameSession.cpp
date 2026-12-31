#include "GameSession.h"
#include <cstdio>

namespace omc {

GameSession& GameSession::instance() {
    static GameSession inst;
    return inst;
}

void GameSession::resetNewGame() {
    chapter = 1;
    stepInChapter = 0;
    clockMinutesFrom23 = 0; // 11:00 PM
    spawnPlayerX = WorldConst::PLAYER_SPAWN_X;
    clueMask = 0;

    checklistInspected = false;
    storageUnlocked = false;
    coolerChecked = false;
    cctvCheckedMissing = false;
    newspaperFound = false;
    photoFound = false;
    finalConfrontationReady = false;
    canEscapeThroughDoor = false;
    lightsOutTension = false;
    storeExitedForEscape = false;
    radioDisabledByHorror = false;
    phoneRinging = false;
    mysteriousSilhouetteWindow = false;
    mysteriousSilhouetteAisle = false;
    waterPurchasesCount = 0;

    continueRequested = false;
    activeEnding = EndingType::NONE;
    activeModal = GameModal::NONE;

    horrorLevel = 0.05f;
    objectiveText = "Read the shift checklist in the employee area";
    lastToastText.clear();
    toastTimer = 0.0f;

    activeCustomer = CustomerId::NONE;
    customerAtCounter = false;
    customerTransactionPending = false;
    customerSpokenTo = false;
}

void GameSession::applyLoadedState(const GameSaveState& saved) {
    resetNewGame();
    if (!saved.valid) {
        return;
    }
    chapter = saved.chapter;
    stepInChapter = saved.stepInChapter;
    clockMinutesFrom23 = saved.clockMinutesFrom23;
    spawnPlayerX = saved.playerX;
    clueMask = saved.clueMask;
    checklistInspected = saved.checklistInspected;
    storageUnlocked = saved.storageUnlocked;
    coolerChecked = saved.coolerChecked;
    cctvCheckedMissing = saved.cctvCheckedMissing;
    newspaperFound = saved.newspaperFound;
    photoFound = saved.photoFound;
    finalConfrontationReady = saved.finalConfrontationReady;
    canEscapeThroughDoor = saved.canEscapeThroughDoor;
    lightsOutTension = saved.lightsOutTension;
    waterPurchasesCount = saved.waterPurchasesCount;
    objectiveText = saved.objectiveText.empty()
        ? "Continue the night shift at Night Owl"
        : saved.objectiveText;

    horrorLevel = static_cast<float>(chapter - 1) * 0.17f;
    if (horrorLevel > 1.0f) horrorLevel = 1.0f;
}

GameSaveState GameSession::snapshotState(float currentPlayerX) const {
    GameSaveState s;
    s.valid = true;
    s.chapter = chapter;
    s.stepInChapter = stepInChapter;
    s.clockMinutesFrom23 = clockMinutesFrom23;
    s.playerX = currentPlayerX;
    s.clueMask = clueMask;
    s.checklistInspected = checklistInspected;
    s.storageUnlocked = storageUnlocked;
    s.coolerChecked = coolerChecked;
    s.cctvCheckedMissing = cctvCheckedMissing;
    s.newspaperFound = newspaperFound;
    s.photoFound = photoFound;
    s.finalConfrontationReady = finalConfrontationReady;
    s.canEscapeThroughDoor = canEscapeThroughDoor;
    s.lightsOutTension = lightsOutTension;
    s.waterPurchasesCount = waterPurchasesCount;
    s.objectiveText = objectiveText;
    return s;
}

bool GameSession::hasClue(ClueId id) const {
    const uint32_t bit = 1u << static_cast<uint32_t>(id);
    return (clueMask & bit) != 0u;
}

void GameSession::addClue(ClueId id) {
    const uint32_t bit = 1u << static_cast<uint32_t>(id);
    if ((clueMask & bit) == 0u) {
        clueMask |= bit;
        const auto& catalog = getClueCatalog();
        const size_t idx = static_cast<size_t>(id);
        if (idx < catalog.size()) {
            lastToastText = "CLUE ADDED: " + catalog[idx].title;
            toastTimer = 4.0f;
        }
    }
}

int GameSession::getClueCount() const {
    int count = 0;
    for (int i = 0; i < static_cast<int>(ClueId::COUNT); ++i) {
        if ((clueMask & (1u << i)) != 0u) {
            ++count;
        }
    }
    return count;
}

const std::array<ClueDef, static_cast<size_t>(ClueId::COUNT)>& GameSession::getClueCatalog() {
    static const std::array<ClueDef, static_cast<size_t>(ClueId::COUNT)> catalog = {{
        {
            ClueId::SHIFT_CHECKLIST,
            "Night Shift Checklist",
            "Night Owl Store - 11:00 PM Shift",
            "Routine tasks left on the corkboard:\n"
            "1. Stock cooler before midnight.\n"
            "2. Monitor front door and counter.\n"
            "3. Keep back storage locked unless restocking.\n"
            "Handwritten margin note: 'Do NOT leave counter unattended in storm.'",
            "ui/clue_checklist.png"
        },
        {
            ClueId::WATER_RECEIPT,
            "Water Receipt #0047",
            "Night Owl Register Duplicate Tape",
            "ITEM: CLEAR SPRING WATER 500ML .... $1.75\n"
            "TENDER: EXACT COINAGE (WET) ....... $1.75\n"
            "TIME: 00:03 AM\n"
            "The paper is smeared with dark rainwater, yet the coins felt icy cold.",
            "ui/clue_receipt.png"
        },
        {
            ClueId::CCTV_TIMECARD,
            "Monitor Footage Note",
            "CAM-02 Counter Feed Anomaly",
            "Recording timestamp: 00:02 AM - 02:18 AM.\n"
            "Alex is visible ringing up a bottle of spring water on the counter.\n"
            "Nobody stands across from him.\n"
            "The bottle lifts slightly in an empty aisle before the register opens.",
            "ui/clue_cctv_still.png"
        },
        {
            ClueId::STORAGE_KEY,
            "Spare Backroom Key",
            "Brass Tag: STORAGE #2",
            "Taped behind the employee locker shelf under a faded jacket.\n"
            "Someone hid it recently -- or years ago, before anyone cared to clean up.",
            "ui/clue_key.png"
        },
        {
            ClueId::NEWSPAPER_CLIP,
            "2019 Newspaper Clipping",
            "Millbrook Gazette - Nov 14, 2019",
            "'UNSOLVED HIT-AND-RUN OUTSIDE NIGHT OWL'\n"
            "A local pedestrian, 38, bled out beside the drainage curb during heavy rain.\n"
            "Police noted lights were ON inside Night Owl 24H, and a clerk was seen "
            "near the glass door -- yet no 911 call was ever placed until dawn.",
            "ui/clue_newspaper.png"
        },
        {
            ClueId::OLD_STAFF_PHOTO,
            "Faded Employee Polaroid",
            "Night Shift Orientation, Autumn 2019",
            "Dated November 2019 on the white border.\n"
            "It shows the former night employee standing behind the exact same register.\n"
            "Same tired eyes. Same navy apron.\n"
            "Written under it: 'ALEX -- WELCOME TO NIGHT OWL'.",
            "ui/clue_photo.png"
        }
    }};
    return catalog;
}

std::string GameSession::formatClockTime() const {
    const int totalMins = (23 * 60) + clockMinutesFrom23;
    const int hour24 = (totalMins / 60) % 24;
    const int mins = totalMins % 60;
    const bool isPM = (hour24 >= 12);
    int hour12 = hour24 % 12;
    if (hour12 == 0) hour12 = 12;
    char buf[24];
    std::snprintf(buf, sizeof(buf), "%d:%02d %s", hour12, mins, isPM ? "PM" : "AM");
    return std::string(buf);
}

std::string GameSession::getChapterTitle() const {
    switch (chapter) {
        case 1: return "Chapter 1: The Night Shift";
        case 2: return "Chapter 2: The First Visit";
        case 3: return "Chapter 3: The Strange Customer";
        case 4: return "Chapter 4: The Missing Footage";
        case 5: return "Chapter 5: The Old Newspaper";
        case 6: return "Chapter 6: The Last Customer";
        default: return "One More Customer";
    }
}

} // namespace omc
