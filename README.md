# One More Customer

A 2D side-view pixel-art psychological horror game built in the **Doriax Engine (v0.9)** using C++ and Lua.

You play as **Alex**, working the solo 11:00 PM to 6:00 AM night shift at **Night Owl Convenience** during a relentless rainstorm. Serve late-night regulars, inspect unsettling anomalies around the store, uncover hidden evidence in the back storage room, and confront a returning customer in a dark raincoat before dawn breaks.

---

## Controls

| Action | Keys / Input |
| --- | --- |
| Move Left / Right | `A` / `D` or `Left` / `Right` |
| Interact / Serve Counter / Advance Dialogue | `E` (or `Space` / `Enter` / Mouse Click in dialogue) |
| Dialogue Choices | `1`–`4`, `W`/`S` or `Up`/`Down` + `Enter`, or Mouse Click |
| Evidence & Clues Binder | `I` or `Tab` |
| Pause & Settings | `Esc` or `P` |

---

## Story & Features

- **Six-Chapter Progression (`11:00 PM` – `6:00 AM`)**:
  1. *The Night Shift* — Begin your shift, review the corkboard duties, check the cooler, and serve taxi driver Arthur Vance.
  2. *The First Visit* — At midnight, a quiet man in a dark raincoat buys a single bottle of spring water (`$1.75`) and asks if you remember him, followed by college student Maya Lin.
  3. *The Strange Customer* — The radio cuts to static as the customer returns (`"Do you remember that rainy night?"`), followed by longtime regular Mrs. Eleanor Sato.
  4. *The Missing Footage* — The door opens on its own, the customer demands why you never helped him, and the security monitor shows Alex ringing up empty air.
  5. *The Old Newspaper* — Unlock the steel backroom door using the hidden locker key to uncover a 2019 hit-and-run newspaper clipping and an old employee Polaroid of Alex.
  6. *The Last Customer* — Before 6:00 AM, face the final question (`"Now do you remember me?"`) or flee into the pouring storm.

- **Three Playable Endings**:
  - **Ending A — Confession**: Admit the truth, call emergency services, and watch dawn break over Night Owl.
  - **Ending B — Denial**: Refuse to remember; at 6:00 AM the security monitor captures what waits behind you.
  - **Ending C — Escape**: Flee out the front door into the rainy street before the final confrontation.

- **Atmospheric Presentation**:
  - Continuous 6-zone side-view environment (`640x360` crisp pixel-art render resolution over `1280x720` crisp UI canvas): Exterior Street, Entrance, Shopping Aisles, Cashier Counter, Employee Backroom, and Storage Room.
  - Dynamic 2D point lighting (`Light2D`), Lua ambient rain streaks (`RainController.lua`), neon buzz (`NeonFlicker.lua`), wall clock pulse (`WallClockLogic.lua`), spatial horizontal audio mixing, persistent checkpoints & settings (`UserSettings`).

---

## Project Architecture

```text
game/
├── project.yaml                  # Doriax project manifest & build/scene registry
├── ProjectBuild.cmake            # Optional custom build rules
├── assets/
│   ├── audio/                    # Ambient loops & gameplay/horror WAV effects
│   ├── fonts/                    # UI pixel, monospace, and serif paper fonts
│   ├── sprites/                  # Store backdrop, animated props, & character sheets
│   └── ui/                       # Dark HUD frames, CCTV feeds, clue illustrations, ending art
├── lua/
│   └── ambient/
│       ├── RainController.lua    # Continuous exterior/window rain streaks
│       ├── NeonFlicker.lua       # Awning neon sign & cooler glow buzz
│       └── WallClockLogic.lua    # Periodic wall clock tick visual pulse
├── scenes/
│   ├── MainMenu.scene            # Title screen & inline settings (ID 100)
│   ├── NightOwlStore.scene       # Main 2D side-view store & street world (ID 101)
│   ├── HUD.scene                 # Clock, chapter, objective, prompts & toasts (ID 102)
│   ├── DialogueUI.scene          # Typewriter dialogue box & branching choices (ID 103)
│   ├── InventoryUI.scene         # Collected clues & evidence inspector (ID 104)
│   ├── SecurityMonitorUI.scene   # Live & archived CCTV camera feed overlay (ID 105)
│   ├── PauseSettingsUI.scene     # Pause menu, volume bars, fullscreen & manual save (ID 106)
│   └── EndingUI.scene            # Multi-ending epilogue & replay screen (ID 107)
└── scripts/
    ├── core/                     # GameTypes, StoryData, SceneHelpers, UIHelpers
    ├── components/               # InteractableObject component descriptor
    ├── managers/                 # GameSession, StoryManager, InteractionManager,
    │                             # DialogueManager, CustomerManager, InventoryManager,
    │                             # HorrorDirector, AudioManager, UIManager, SaveLoadManager
    └── controllers/              # MainMenuController, StoreSceneController,
                                  # PlayerController, CustomerController, HudController,
                                  # DialogueController, InventoryController, CctvController,
                                  # PauseSettingsController, EndingController
```

---

## Building & Running

### Option 1: Open in Doriax Editor
1. Open Doriax Editor (`v0.9`) and load this directory (`project.yaml`).
2. Press **Play** on `scenes/MainMenu.scene` (or `scenes/NightOwlStore.scene` to jump straight into the shift).

### Option 2: Command-Line Build (Linux)
```bash
doriax-editor ide --project .
cmake --preset doriax -S .
cmake --build .doriax/externalbuild -j4
./.doriax/externalbuild/OneMoreCustomer
```

### Exporting
```bash
doriax-editor export --project . --out ./build/export --backend opengl
```
