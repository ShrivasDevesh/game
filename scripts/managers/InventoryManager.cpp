#include "InventoryManager.h"
#include "GameSession.h"
#include "AudioManager.h"

namespace omc {

void InventoryManager::init(AudioManager* audio) {
    audioMgr = audio;
}

bool InventoryManager::collectClue(ClueId id) {
    auto& session = GameSession::instance();
    if (session.hasClue(id)) {
        return false;
    }
    session.addClue(id);
    if (audioMgr) {
        if (id == ClueId::STORAGE_KEY) {
            audioMgr->playUnlockDoor();
        } else {
            audioMgr->playPaperRustle();
        }
    }
    return true;
}

bool InventoryManager::hasClue(ClueId id) const {
    return GameSession::instance().hasClue(id);
}

int InventoryManager::getClueCount() const {
    return GameSession::instance().getClueCount();
}

std::vector<ClueDef> InventoryManager::getCollectedClues() const {
    std::vector<ClueDef> result;
    const auto& catalog = GameSession::getClueCatalog();
    const auto& session = GameSession::instance();
    for (const auto& def : catalog) {
        if (session.hasClue(def.id)) {
            result.push_back(def);
        }
    }
    return result;
}

} // namespace omc
