#pragma once

#include "../core/GameTypes.h"
#include <vector>

namespace omc {

class AudioManager;

class InventoryManager {
public:
    void init(AudioManager* audio);
    bool collectClue(ClueId id);
    bool hasClue(ClueId id) const;
    int getClueCount() const;
    std::vector<ClueDef> getCollectedClues() const;

private:
    AudioManager* audioMgr = nullptr;
};

} // namespace omc
