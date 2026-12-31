#include "SaveLoadManager.h"
#include "GameSession.h"
#include "UserSettings.h"
#include "AudioSystem.h"
#include "System.h"

using namespace doriax;

namespace omc {

SettingsData SaveLoadManager::loadSettings() {
    SettingsData s;
    s.masterVolume = UserSettings::getFloatForKey("omc_set_master", 0.85f);
    s.musicVolume  = UserSettings::getFloatForKey("omc_set_music", 0.70f);
    s.sfxVolume    = UserSettings::getFloatForKey("omc_set_sfx", 0.90f);
    s.fullscreen   = UserSettings::getBoolForKey("omc_set_fullscreen", false);
    return s;
}

void SaveLoadManager::saveSettings(const SettingsData& s) {
    UserSettings::setFloatForKey("omc_set_master", s.masterVolume);
    UserSettings::setFloatForKey("omc_set_music", s.musicVolume);
    UserSettings::setFloatForKey("omc_set_sfx", s.sfxVolume);
    UserSettings::setBoolForKey("omc_set_fullscreen", s.fullscreen);
    AudioSystem::setGlobalVolume(s.masterVolume);
}

void SaveLoadManager::applyDisplaySettings(const SettingsData& s) {
    AudioSystem::setGlobalVolume(s.masterVolume);
    const bool currentlyFull = System::instance().isFullscreen();
    if (s.fullscreen && !currentlyFull) {
        System::instance().requestFullscreen();
    } else if (!s.fullscreen && currentlyFull) {
        System::instance().exitFullscreen();
    }
}

bool SaveLoadManager::hasSavedGame() {
    return UserSettings::getBoolForKey("omc_save_valid", false);
}

GameSaveState SaveLoadManager::loadGame() {
    GameSaveState st;
    st.valid = UserSettings::getBoolForKey("omc_save_valid", false);
    if (!st.valid) {
        return st;
    }
    st.chapter                = UserSettings::getIntegerForKey("omc_save_chapter", 1);
    st.stepInChapter          = UserSettings::getIntegerForKey("omc_save_step", 0);
    st.clockMinutesFrom23     = UserSettings::getIntegerForKey("omc_save_clock", 0);
    st.playerX                = UserSettings::getFloatForKey("omc_save_px", WorldConst::PLAYER_SPAWN_X);
    st.clueMask               = static_cast<uint32_t>(UserSettings::getIntegerForKey("omc_save_clues", 0));
    st.checklistInspected     = UserSettings::getBoolForKey("omc_save_checklist", false);
    st.storageUnlocked        = UserSettings::getBoolForKey("omc_save_storage", false);
    st.coolerChecked          = UserSettings::getBoolForKey("omc_save_cooler", false);
    st.cctvCheckedMissing     = UserSettings::getBoolForKey("omc_save_cctv", false);
    st.newspaperFound         = UserSettings::getBoolForKey("omc_save_news", false);
    st.photoFound             = UserSettings::getBoolForKey("omc_save_photo", false);
    st.finalConfrontationReady = UserSettings::getBoolForKey("omc_save_final", false);
    st.canEscapeThroughDoor   = UserSettings::getBoolForKey("omc_save_escape", false);
    st.lightsOutTension       = UserSettings::getBoolForKey("omc_save_lightsout", false);
    st.waterPurchasesCount    = UserSettings::getIntegerForKey("omc_save_waters", 0);
    st.objectiveText          = UserSettings::getStringForKey("omc_save_obj", "Continue the night shift");
    return st;
}

void SaveLoadManager::saveGame(const GameSaveState& st) {
    UserSettings::setBoolForKey("omc_save_valid", st.valid);
    UserSettings::setIntegerForKey("omc_save_chapter", st.chapter);
    UserSettings::setIntegerForKey("omc_save_step", st.stepInChapter);
    UserSettings::setIntegerForKey("omc_save_clock", st.clockMinutesFrom23);
    UserSettings::setFloatForKey("omc_save_px", st.playerX);
    UserSettings::setIntegerForKey("omc_save_clues", static_cast<int>(st.clueMask));
    UserSettings::setBoolForKey("omc_save_checklist", st.checklistInspected);
    UserSettings::setBoolForKey("omc_save_storage", st.storageUnlocked);
    UserSettings::setBoolForKey("omc_save_cooler", st.coolerChecked);
    UserSettings::setBoolForKey("omc_save_cctv", st.cctvCheckedMissing);
    UserSettings::setBoolForKey("omc_save_news", st.newspaperFound);
    UserSettings::setBoolForKey("omc_save_photo", st.photoFound);
    UserSettings::setBoolForKey("omc_save_final", st.finalConfrontationReady);
    UserSettings::setBoolForKey("omc_save_escape", st.canEscapeThroughDoor);
    UserSettings::setBoolForKey("omc_save_lightsout", st.lightsOutTension);
    UserSettings::setIntegerForKey("omc_save_waters", st.waterPurchasesCount);
    UserSettings::setStringForKey("omc_save_obj", st.objectiveText);
}

void SaveLoadManager::clearSavedGame() {
    UserSettings::setBoolForKey("omc_save_valid", false);
}

void SaveLoadManager::markEndingUnlocked(EndingType ending) {
    if (ending == EndingType::CONFESSION) {
        UserSettings::setBoolForKey("omc_end_a", true);
        GameSession::instance().endingAUnlocked = true;
    } else if (ending == EndingType::DENIAL) {
        UserSettings::setBoolForKey("omc_end_b", true);
        GameSession::instance().endingBUnlocked = true;
    } else if (ending == EndingType::ESCAPE) {
        UserSettings::setBoolForKey("omc_end_c", true);
        GameSession::instance().endingCUnlocked = true;
    }
}

void SaveLoadManager::loadUnlockedEndings(bool& outA, bool& outB, bool& outC) {
    outA = UserSettings::getBoolForKey("omc_end_a", false);
    outB = UserSettings::getBoolForKey("omc_end_b", false);
    outC = UserSettings::getBoolForKey("omc_end_c", false);
}

} // namespace omc
