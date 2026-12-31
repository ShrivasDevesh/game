#pragma once

#include "GameTypes.h"
#include <array>
#include <string>

namespace omc {

// Live scene-agnostic game session container.
// Persists across scene loads cleanly (e.g., MainMenu <-> NightOwlStore) while scene managers
// keep ECS entities strictly within their owning Scene.
class GameSession {
public:
    static GameSession& instance();

    void resetNewGame();
    void applyLoadedState(const GameSaveState& saved);
    GameSaveState snapshotState(float currentPlayerX) const;

    // Clues
    bool hasClue(ClueId id) const;
    void addClue(ClueId id);
    int getClueCount() const;
    static const std::array<ClueDef, static_cast<size_t>(ClueId::COUNT)>& getClueCatalog();

    // Formatting helpers
    std::string formatClockTime() const;
    std::string getChapterTitle() const;

    // Session State
    int chapter = 1;
    int stepInChapter = 0;
    int clockMinutesFrom23 = 0; // 0 = 11:00 PM .. 420 = 6:00 AM
    float spawnPlayerX = WorldConst::PLAYER_SPAWN_X;
    uint32_t clueMask = 0;

    bool checklistInspected = false;
    bool storageUnlocked = false;
    bool coolerChecked = false;
    bool cctvCheckedMissing = false;
    bool newspaperFound = false;
    bool photoFound = false;
    bool finalConfrontationReady = false;
    bool canEscapeThroughDoor = false;
    bool lightsOutTension = false;
    bool storeExitedForEscape = false;
    bool radioDisabledByHorror = false;
    bool phoneRinging = false;
    bool mysteriousSilhouetteWindow = false;
    bool mysteriousSilhouetteAisle = false;
    int waterPurchasesCount = 0;

    bool continueRequested = false;
    EndingType activeEnding = EndingType::NONE;
    GameModal activeModal = GameModal::NONE;
    double modalInputLockUntil = 0.0;

    float horrorLevel = 0.0f; // 0.0 (normal) -> 1.0 (peak tension)
    std::string objectiveText = "Check your employee shift checklist on the backroom corkboard";
    std::string lastToastText;
    float toastTimer = 0.0f;

    // Current customer tracking
    CustomerId activeCustomer = CustomerId::NONE;
    bool customerAtCounter = false;
    bool customerTransactionPending = false;
    bool customerSpokenTo = false;

    SettingsData settings;
    bool endingAUnlocked = false;
    bool endingBUnlocked = false;
    bool endingCUnlocked = false;

private:
    GameSession() = default;
};

} // namespace omc
