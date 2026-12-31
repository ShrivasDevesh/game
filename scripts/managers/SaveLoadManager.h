#pragma once

#include "../core/GameTypes.h"

namespace omc {

class SaveLoadManager {
public:
    static SettingsData loadSettings();
    static void saveSettings(const SettingsData& s);
    static void applyDisplaySettings(const SettingsData& s);

    static bool hasSavedGame();
    static GameSaveState loadGame();
    static void saveGame(const GameSaveState& state);
    static void clearSavedGame();

    static void markEndingUnlocked(EndingType ending);
    static void loadUnlockedEndings(bool& outA, bool& outB, bool& outC);
};

} // namespace omc
