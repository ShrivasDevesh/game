#pragma once

#include "GameTypes.h"
#include <unordered_map>
#include <string>

namespace omc {

class StoryData {
public:
    static const std::unordered_map<std::string, DialogueNode>& getDialogueNodes();
};

} // namespace omc
