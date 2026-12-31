#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace omc {

enum class ChapterId : int {
    THE_NIGHT_SHIFT    = 1, // 11:00 PM - Opening tasks & Arthur Vance
    THE_FIRST_VISIT    = 2, // 12:00 AM - Mysterious Customer Visit 1 + Maya Lin
    THE_STRANGE_CUST   = 3, // 01:30 AM - Mysterious Customer Visit 2 + Mrs. Sato
    THE_MISSING_FOOT   = 4, // 03:00 AM - Mysterious Visit 3 + Empty CCTV & Storage Key
    THE_OLD_NEWSPAPER  = 5, // 04:30 AM - Storage room discovery, Newspaper & Photo + Visit 4
    THE_LAST_CUSTOMER  = 6  // 05:50 AM - Final confrontation & Choice / Endings
};

enum class CustomerId : int {
    NONE            = 0,
    TAXI_DRIVER     = 1, // Arthur Vance
    STUDENT         = 2, // Maya Lin
    ELDERLY_WOMAN   = 3, // Mrs. Eleanor Sato
    MYSTERIOUS_MAN  = 4  // Raincoat man (Arthur -> actually unnamed victim Thomas Mercer)
};

enum class ClueId : int {
    SHIFT_CHECKLIST = 0, // Back-office clipboard task sheet
    WATER_RECEIPT   = 1, // Receipt #0047 - "1x Spring Water $1.75"
    CCTV_TIMECARD   = 2, // Printed frame anomaly from Security Monitor
    STORAGE_KEY     = 3, // Brass spare key taped inside Employee Locker
    NEWSPAPER_CLIP  = 4, // "Night Owl Road Hit-and-Run Remains Unsolved"
    OLD_STAFF_PHOTO = 5, // Torn Polaroid of 2019 Night Clerk: Alex
    COUNT           = 6
};

enum class EndingType : int {
    NONE       = 0,
    CONFESSION = 1, // Ending A: Admit truth & call emergency services
    DENIAL     = 2, // Ending B: Claim no memory; CCTV shows Alex alone + figure behind him
    ESCAPE     = 3  // Ending C: Flee out front door before final conversation
};

enum class GameModal : int {
    NONE        = 0,
    DIALOGUE    = 1,
    INVENTORY   = 2,
    CCTV        = 3,
    PAUSE       = 4,
    ENDING      = 5
};

enum class InteractableId : int {
    NONE            = 0,
    FRONT_DOOR      = 1,  // X ~ 570
    SNACK_SHELF     = 2,  // X ~ 760
    GOODS_SHELF     = 3,  // X ~ 880
    DRINK_COOLER    = 4,  // X ~ 1005
    CASH_REGISTER   = 5,  // X ~ 1152
    COUNTER_SPOT    = 6,  // X ~ 1185 (talk directly to customer if register not needed)
    RADIO           = 7,  // X ~ 1218
    TELEPHONE       = 8,  // X ~ 1246
    SECURITY_MON    = 9,  // X ~ 1280
    WALL_CLOCK      = 10, // X ~ 1315
    EMPLOYEE_LOCKER = 11, // X ~ 1425
    CORKBOARD       = 12, // X ~ 1495
    STORAGE_DOOR    = 13, // X ~ 1578
    NEWSPAPER_CRATE = 14, // X ~ 1685
    STORAGE_RACK    = 15  // X ~ 1805
};

enum class HorrorEventId : int {
    NONE                  = 0,
    LIGHT_FLICKER         = 1,
    RADIO_CUTOUT          = 2,
    PHANTOM_DOOR          = 3,
    SILENT_PHONE          = 4,
    CCTV_ANOMALY          = 5,
    STORAGE_VOICE         = 6,
    MYSTERIOUS_WINDOW     = 7,
    MYSTERIOUS_AISLE      = 8
};

struct SettingsData {
    float masterVolume = 0.85f;
    float musicVolume  = 0.70f;
    float sfxVolume    = 0.90f;
    bool  fullscreen   = false;
};

struct ClueDef {
    ClueId id = ClueId::SHIFT_CHECKLIST;
    std::string title;
    std::string subtitle;
    std::string description;
    std::string texturePath;
};

struct DialogueChoice {
    std::string label;
    std::string nextNodeId;
    std::string actionTag;
};

struct DialogueLine {
    std::string speaker;
    std::string portraitTag; // "alex", "mysterious", "taxi", "student", "elderly", "narrator", "phone"
    std::string text;
};

struct DialogueNode {
    std::string id;
    std::vector<DialogueLine> lines;
    std::vector<DialogueChoice> choices;
    std::string nextNodeId;
    std::string onCompleteAction;
};

struct GameSaveState {
    bool valid = false;
    int chapter = 1;
    int stepInChapter = 0;
    int clockMinutesFrom23 = 0; // 0 = 11:00 PM, 60 = 12:00 AM, 420 = 6:00 AM
    float playerX = 1190.0f;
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
    int waterPurchasesCount = 0;
    std::string objectiveText = "Inspect the employee corkboard checklist";
};

namespace WorldConst {
    constexpr int PIXEL_VIEW_W = 640;
    constexpr int PIXEL_VIEW_H = 360;

    constexpr float FLOOR_TOP_Y       = 64.0f;
    constexpr float EXTERIOR_GROUND_Y = 72.0f;
    constexpr float PLAYER_SPAWN_X    = 1190.0f;
    constexpr float COUNTER_SERVE_X   = 1110.0f; // Where standing customer stops in front of counter
    constexpr float DOOR_X            = 570.0f;
    constexpr float DOOR_OUTSIDE_X    = 360.0f;
    constexpr float STREETLIGHT_X     = 220.0f;
    constexpr float STORAGE_DOOR_X    = 1578.0f;

    constexpr float INTERIOR_MIN_X    = 516.0f;
    constexpr float INTERIOR_MAX_X    = 1880.0f;
    constexpr float EXTERIOR_MIN_X    = 40.0f;
    constexpr float STORAGE_LOCK_X    = 1554.0f;
    constexpr float CAMERA_MIN_X      = 320.0f;
    constexpr float CAMERA_MAX_X      = 1600.0f;
}

} // namespace omc
