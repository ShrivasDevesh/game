#include "HudController.h"
#include "StoreSceneController.h"
#include "../core/UIHelpers.h"
#include "../managers/GameSession.h"
#include "Text.h"
#include "Button.h"

using namespace doriax;

HudController::HudController(Scene* scene, Entity entity)
    : ScriptBase(scene, entity) {
    subTagPrefix = "hud_" + std::to_string(reinterpret_cast<std::uintptr_t>(this));
    REGISTER_ENGINE_EVENT(onSceneLoaded);
    REGISTER_ENGINE_EVENT(onUpdate);
}

HudController::~HudController() {
    if (scene) {
        scene->removeSubscriptionsByTag(subTagPrefix);
    }
    UNREGISTER_ENGINE_EVENT(onSceneLoaded);
    UNREGISTER_ENGINE_EVENT(onUpdate);
}

void HudController::onSceneLoaded() {
    buildUI();
}

void HudController::buildUI() {
    if (uiBuilt || !scene) return;
    uiBuilt = true;

    using namespace omc::UIHelpers;

    // Top-left status card (Time + Chapter + Current Objective)
    createPanelBox(scene, "HudTopLeftPanel", "ui/panel_dark.png",
                   20.0f, 18.0f, 442.0f, 92.0f, 10, Vector4(1, 1, 1, 0.90f));

    timeTextEnt = createTextLabel(
        scene, "HudClockText", "11:00 PM", "fonts/mono_bold.ttf", 24,
        34.0f, 26.0f, 150.0f, false, Vector4(0.95f, 0.78f, 0.42f, 1.0f));

    chapterTextEnt = createTextLabel(
        scene, "HudChapterText", "Chapter 1: The Night Shift", "fonts/mono_regular.ttf", 14,
        172.0f, 32.0f, 280.0f, false, Vector4(0.62f, 0.78f, 0.80f, 1.0f));

    objectiveTextEnt = createTextLabel(
        scene, "HudObjectiveText", "Inspect employee corkboard", "fonts/mono_regular.ttf", 14,
        34.0f, 64.0f, 412.0f, true, Vector4(0.88f, 0.89f, 0.85f, 1.0f));

    // Top-right quick buttons ([I] Clues, [ESC] Menu)
    clueBtnEnt = createActionButton(
        scene, "HudCluesBtn", "[I] Clues (0/6)", "fonts/mono_regular.ttf", 14,
        952.0f, 18.0f, 170.0f, 38.0f, subTagPrefix + "_clues",
        []() {
            if (auto* ctrl = StoreSceneController::active()) {
                ctrl->audio().playUiClick();
                ctrl->ui().toggleModal(omc::GameModal::INVENTORY);
            }
        });

    pauseBtnEnt = createActionButton(
        scene, "HudPauseBtn", "[ESC] Pause", "fonts/mono_regular.ttf", 14,
        1132.0f, 18.0f, 128.0f, 38.0f, subTagPrefix + "_pause",
        []() {
            if (auto* ctrl = StoreSceneController::active()) {
                ctrl->audio().playUiClick();
                ctrl->ui().toggleModal(omc::GameModal::PAUSE);
            }
        });

    // Bottom-center interaction prompt pill
    promptPanelEnt = createPanelBox(
        scene, "HudPromptPanel", "ui/panel_dialogue.png",
        410.0f, 650.0f, 460.0f, 44.0f, 10, Vector4(1, 1, 1, 0.92f));
    promptTextEnt = createTextLabel(
        scene, "HudPromptText", "", "fonts/mono_bold.ttf", 16,
        420.0f, 661.0f, 440.0f, false, Vector4(0.98f, 0.84f, 0.45f, 1.0f), TextAlign::CENTER);
    Object(scene, promptPanelEnt).setVisible(false);
    Object(scene, promptTextEnt).setVisible(false);

    // Top-center clue toast banner cleanly framed between TopLeft (x=462) and CluesBtn (x=952)
    toastPanelEnt = createPanelBox(
        scene, "HudToastPanel", "ui/panel_dialogue.png",
        476.0f, 18.0f, 460.0f, 42.0f, 10, Vector4(1, 0.96f, 0.85f, 0.96f));
    toastTextEnt = createTextLabel(
        scene, "HudToastText", "", "fonts/mono_bold.ttf", 14,
        486.0f, 29.0f, 440.0f, false, Vector4(0.98f, 0.86f, 0.48f, 1.0f), TextAlign::CENTER);
    Object(scene, toastPanelEnt).setVisible(false);
    Object(scene, toastTextEnt).setVisible(false);
}

void HudController::onUpdate() {
    if (!scene || !Engine::isSceneRunning(scene)) {
        return;
    }
    buildUI();

    const auto& session = omc::GameSession::instance();
    const bool showHud = (session.activeModal != omc::GameModal::ENDING);

    const std::string clockStr = session.formatClockTime();
    if (clockStr != lastClock && scene->isEntityCreated(timeTextEnt)) {
        lastClock = clockStr;
        Text(scene, timeTextEnt).setText(clockStr);
    }

    const std::string chapStr = session.getChapterTitle();
    if (chapStr != lastChapter && scene->isEntityCreated(chapterTextEnt)) {
        lastChapter = chapStr;
        Text(scene, chapterTextEnt).setText(chapStr);
    }

    if (session.objectiveText != lastObjective && scene->isEntityCreated(objectiveTextEnt)) {
        lastObjective = session.objectiveText;
        Text(scene, objectiveTextEnt).setText(lastObjective);
    }

    const int clueCount = session.getClueCount();
    if (clueCount != lastClueCount && scene->isEntityCreated(clueBtnEnt)) {
        lastClueCount = clueCount;
        Button(scene, clueBtnEnt).setLabel("[I] Clues (" + std::to_string(clueCount) + "/6)");
    }

    std::string promptStr;
    if (showHud && session.activeModal == omc::GameModal::NONE) {
        if (auto* ctrl = StoreSceneController::active()) {
            promptStr = ctrl->ui().getPromptText();
        }
    }
    const bool promptVis = !promptStr.empty();
    if (scene->isEntityCreated(promptPanelEnt)) Object(scene, promptPanelEnt).setVisible(promptVis);
    if (scene->isEntityCreated(promptTextEnt)) {
        Object(scene, promptTextEnt).setVisible(promptVis);
        if (promptVis && promptStr != lastPrompt) {
            lastPrompt = promptStr;
            Text(scene, promptTextEnt).setText(promptStr);
        }
    }

    const bool toastVis = showHud && !session.lastToastText.empty() && session.toastTimer > 0.0f;
    if (scene->isEntityCreated(toastPanelEnt)) Object(scene, toastPanelEnt).setVisible(toastVis);
    if (scene->isEntityCreated(toastTextEnt)) {
        Object(scene, toastTextEnt).setVisible(toastVis);
        if (toastVis && session.lastToastText != lastToast) {
            lastToast = session.lastToastText;
            Text(scene, toastTextEnt).setText(lastToast);
        }
    }
}
