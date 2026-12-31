#include "EndingController.h"
#include "StoreSceneController.h"
#include "../core/UIHelpers.h"
#include "../managers/GameSession.h"
#include "../managers/SaveLoadManager.h"
#include "SceneManager.h"
#include "Text.h"
#include "Image.h"
#include "Button.h"

using namespace doriax;

EndingController::EndingController(Scene* scene, Entity entity)
    : ScriptBase(scene, entity) {
    subTagPrefix = "end_" + std::to_string(reinterpret_cast<std::uintptr_t>(this));
    REGISTER_ENGINE_EVENT(onSceneLoaded);
    REGISTER_ENGINE_EVENT(onUpdate);
}

EndingController::~EndingController() {
    if (scene) {
        scene->removeSubscriptionsByTag(subTagPrefix);
    }
    UNREGISTER_ENGINE_EVENT(onSceneLoaded);
    UNREGISTER_ENGINE_EVENT(onUpdate);
}

void EndingController::onSceneLoaded() {
    lastSyncedEnding = -1;
}

void EndingController::buildUI() {
    if (uiBuilt || !scene) return;
    uiBuilt = true;

    using namespace omc::UIHelpers;

    createPanelBox(scene, "EndBackdrop", "ui/panel_dark.png",
                   0.0f, 0.0f, 1280.0f, 720.0f, 2, Vector4(0.02f, 0.02f, 0.03f, 0.96f));

    createPanelBox(scene, "EndCard", "ui/panel_dark.png",
                   170.0f, 44.0f, 940.0f, 632.0f, 12, Vector4(1, 1, 1, 0.98f));

    Image art(scene);
    art.setEntityOwned(false);
    art.setName("EndArtwork");
    art.setUsingAnchors(false);
    art.setTexture("ui/ending_confession.png");
    art.setPosition(340.0f, 70.0f, 0.0f);
    art.setSize(600, 310);
    artImgEnt = art.getEntity();

    titleTxtEnt = createTextLabel(
        scene, "EndTitle", "", "fonts/mono_bold.ttf", 26,
        210.0f, 398.0f, 860.0f, false, Vector4(0.96f, 0.84f, 0.46f, 1.0f), TextAlign::CENTER);

    subtitleTxtEnt = createTextLabel(
        scene, "EndSubtitle", "", "fonts/mono_regular.ttf", 15,
        210.0f, 434.0f, 860.0f, false, Vector4(0.62f, 0.78f, 0.82f, 1.0f), TextAlign::CENTER);

    bodyTxtEnt = createTextLabel(
        scene, "EndBody", "", "fonts/serif_paper.ttf", 18,
        230.0f, 470.0f, 820.0f, true, Vector4(0.90f, 0.90f, 0.87f, 1.0f), TextAlign::CENTER);

    unlockedTxtEnt = createTextLabel(
        scene, "EndUnlocked", "", "fonts/mono_regular.ttf", 14,
        210.0f, 578.0f, 860.0f, false, Vector4(0.65f, 0.72f, 0.74f, 1.0f), TextAlign::CENTER);

    createActionButton(
        scene, "EndPlayAgainBtn", "Begin New Shift", "fonts/mono_bold.ttf", 16,
        340.0f, 610.0f, 270.0f, 46.0f, subTagPrefix + "_again",
        []() {
            if (auto* ctrl = StoreSceneController::active()) ctrl->audio().playUiClick();
            omc::GameSession::instance().resetNewGame();
            SceneManager::loadScene("NightOwlStore");
        });

    createActionButton(
        scene, "EndMenuBtn", "Return to Main Menu", "fonts/mono_regular.ttf", 16,
        670.0f, 610.0f, 270.0f, 46.0f, subTagPrefix + "_menu",
        []() {
            if (auto* ctrl = StoreSceneController::active()) ctrl->audio().playUiClick();
            omc::GameSession::instance().activeModal = omc::GameModal::NONE;
            SceneManager::loadScene("MainMenu");
        });
}

void EndingController::syncEndingContent() {
    if (!uiBuilt || !scene) return;
    const auto& session = omc::GameSession::instance();
    const int eVal = static_cast<int>(session.activeEnding);
    if (eVal == lastSyncedEnding) return;
    lastSyncedEnding = eVal;

    std::string artPath = "ui/ending_confession.png";
    std::string title = "ENDING A: CONFESSION";
    std::string sub   = "06:02 AM -- DAWN ARRIVES OVER NIGHT OWL";
    std::string body  =
        "Alex stops running from the memory. As he dials emergency dispatch and whispers his "
        "confession over the store landline, the rain slows outside and morning light floods "
        "the linoleum floor. The dark raincoat is gone -- leaving only an unopened bottle of water.";
    Vector4 titleCol(0.95f, 0.85f, 0.48f, 1.0f);

    if (session.activeEnding == omc::EndingType::DENIAL) {
        artPath = "ui/ending_denial.png";
        title = "ENDING B: DENIAL";
        sub   = "06:00 AM -- CAM-02 SECURITY ARCHIVE";
        body  =
            "Alex forces himself to look away and insists the stranger never existed. When the clock "
            "strikes six, the security monitor crackles on: Alex is standing completely alone at the "
            "register, talking to empty air -- until the dark reflection steps closer behind his glass.";
        titleCol = Vector4(0.88f, 0.36f, 0.38f, 1.0f);
    } else if (session.activeEnding == omc::EndingType::ESCAPE) {
        artPath = "ui/ending_escape.png";
        title = "ENDING C: ESCAPE";
        sub   = "05:54 AM -- MILLBROOK ROAD";
        body  =
            "Panicked before the final confrontation, Alex tears open the glass door and sprints out "
            "into the freezing downpour. The empty street stretches endlessly toward Route 9 -- and "
            "beneath the lonely amber streetlamp, the same customer waits with a bottle of water.";
        titleCol = Vector4(0.55f, 0.82f, 0.94f, 1.0f);
    }

    if (scene->isEntityCreated(artImgEnt))      Image(scene, artImgEnt).setTexture(artPath);
    if (scene->isEntityCreated(titleTxtEnt))    { Text t(scene, titleTxtEnt); t.setText(title); t.setColor(titleCol); }
    if (scene->isEntityCreated(subtitleTxtEnt)) Text(scene, subtitleTxtEnt).setText(sub);
    if (scene->isEntityCreated(bodyTxtEnt))     Text(scene, bodyTxtEnt).setText(body);

    bool a = false, b = false, c = false;
    omc::SaveLoadManager::loadUnlockedEndings(a, b, c);
    std::string status = "Endings Unlocked:   [A Confession: ";
    status += (a ? "YES" : "---");
    status += "]   [B Denial: ";
    status += (b ? "YES" : "---");
    status += "]   [C Escape: ";
    status += (c ? "YES" : "---");
    status += "]";
    if (scene->isEntityCreated(unlockedTxtEnt)) Text(scene, unlockedTxtEnt).setText(status);
}

void EndingController::onUpdate() {
    if (!scene || !Engine::isSceneRunning(scene)) return;
    buildUI();
    syncEndingContent();
}
