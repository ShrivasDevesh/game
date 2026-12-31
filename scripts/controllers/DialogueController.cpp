#include "DialogueController.h"
#include "StoreSceneController.h"
#include "../core/UIHelpers.h"
#include "../managers/GameSession.h"
#include "Input.h"
#include "Text.h"
#include "Button.h"
#include "Image.h"

using namespace doriax;

DialogueController::DialogueController(Scene* scene, Entity entity)
    : ScriptBase(scene, entity) {
    subTagPrefix = "dlg_" + std::to_string(reinterpret_cast<std::uintptr_t>(this));
    choiceBtns.fill(NULL_ENTITY);
    REGISTER_ENGINE_EVENT(onSceneLoaded);
    REGISTER_ENGINE_EVENT(onUpdate);
    REGISTER_ENGINE_EVENT(onKeyDown);
    REGISTER_ENGINE_EVENT(onMouseDown);
}

DialogueController::~DialogueController() {
    if (scene) {
        scene->removeSubscriptionsByTag(subTagPrefix);
    }
    UNREGISTER_ENGINE_EVENT(onSceneLoaded);
    UNREGISTER_ENGINE_EVENT(onUpdate);
    UNREGISTER_ENGINE_EVENT(onKeyDown);
    UNREGISTER_ENGINE_EVENT(onMouseDown);
}

void DialogueController::onSceneLoaded() {
}

void DialogueController::buildUI() {
    if (uiBuilt || !scene) return;
    uiBuilt = true;

    using namespace omc::UIHelpers;

    // Main dialogue container at bottom
    boxPanelEnt = createPanelBox(
        scene, "DlgBoxPanel", "ui/panel_dialogue.png",
        130.0f, 456.0f, 1020.0f, 232.0f, 12, Vector4(1, 1, 1, 0.96f));

    speakerBgEnt = createPanelBox(
        scene, "DlgSpeakerTag", "ui/panel_dark.png",
        156.0f, 434.0f, 240.0f, 36.0f, 8, Vector4(0.18f, 0.25f, 0.30f, 1.0f));

    speakerTextEnt = createTextLabel(
        scene, "DlgSpeakerName", "ALEX", "fonts/mono_bold.ttf", 17,
        172.0f, 442.0f, 210.0f, false, Vector4(0.95f, 0.85f, 0.50f, 1.0f));

    bodyTextEnt = createTextLabel(
        scene, "DlgBodyText", "", "fonts/mono_regular.ttf", 20,
        166.0f, 488.0f, 945.0f, true, Vector4(0.92f, 0.93f, 0.89f, 1.0f));

    hintTextEnt = createTextLabel(
        scene, "DlgHintText", "[SPACE / E / CLICK] Next", "fonts/mono_regular.ttf", 13,
        820.0f, 654.0f, 310.0f, false, Vector4(0.58f, 0.65f, 0.66f, 1.0f), TextAlign::RIGHT);

    for (int i = 0; i < 4; ++i) {
        const float y = 394.0f - static_cast<float>(i) * 52.0f;
        choiceBtns[i] = createActionButton(
            scene, "DlgChoiceBtn_" + std::to_string(i), "",
            "fonts/mono_regular.ttf", 17,
            260.0f, y, 760.0f, 44.0f,
            subTagPrefix + "_c" + std::to_string(i),
            [i]() {
                if (auto* ctrl = StoreSceneController::active()) {
                    ctrl->dialogue().chooseOption(i);
                }
            });
        Object(scene, choiceBtns[i]).setVisible(false);
    }
}

void DialogueController::syncView() {
    auto* ctrl = StoreSceneController::active();
    if (!ctrl) return;

    auto& dlg = ctrl->dialogue();
    const omc::DialogueLine* line = dlg.getCurrentLine();
    if (!line) return;

    if (line->speaker != lastSpeaker) {
        lastSpeaker = line->speaker;
        if (scene->isEntityCreated(speakerTextEnt)) {
            Text st(scene, speakerTextEnt);
            st.setText(lastSpeaker);
            if (line->portraitTag == "mysterious") {
                st.setColor(0.84f, 0.34f, 0.36f, 1.0f);
            } else if (line->portraitTag == "alex") {
                st.setColor(0.95f, 0.83f, 0.48f, 1.0f);
            } else if (line->portraitTag == "phone") {
                st.setColor(0.54f, 0.90f, 0.72f, 1.0f);
            } else {
                st.setColor(0.58f, 0.84f, 0.92f, 1.0f);
            }
        }
    }

    if (line->text != lastBody) {
        lastBody = line->text;
        lastVisibleChars = -2;
        if (scene->isEntityCreated(bodyTextEnt)) {
            Text(scene, bodyTextEnt).setText(lastBody);
        }
    }

    const int visChars = dlg.getVisibleCharCount();
    if (visChars != lastVisibleChars && scene->isEntityCreated(bodyTextEnt)) {
        lastVisibleChars = visChars;
        Text(scene, bodyTextEnt).setVisibleCharacters(visChars);
    }

    const bool choicesReady = dlg.hasChoicesReady();
    const omc::DialogueNode* node = dlg.getCurrentNode();
    const int numChoices = (choicesReady && node) ? static_cast<int>(node->choices.size()) : 0;
    const int selIdx = dlg.getSelectedChoice();

    if (numChoices != lastChoiceCount || selIdx != lastSelectedIdx) {
        lastChoiceCount = numChoices;
        lastSelectedIdx = selIdx;

        for (int i = 0; i < 4; ++i) {
            const bool show = (i < numChoices);
            if (scene->isEntityCreated(choiceBtns[i])) {
                Object(scene, choiceBtns[i]).setVisible(show);
                if (show) {
                    Button btn(scene, choiceBtns[i]);
                    const std::string prefix = std::to_string(i + 1) + ". ";
                    btn.setLabel((i == selIdx ? "> " : "  ") + prefix + node->choices[i].label);
                    if (i == selIdx) {
                        btn.setLabelColor(0.98f, 0.88f, 0.50f, 1.0f);
                    } else {
                        btn.setLabelColor(0.84f, 0.86f, 0.84f, 1.0f);
                    }
                }
            }
        }

        if (scene->isEntityCreated(hintTextEnt)) {
            Text(scene, hintTextEnt).setText(
                numChoices > 0
                    ? "[1-" + std::to_string(numChoices) + " / ENTER / CLICK] Choose"
                    : "[SPACE / E / CLICK] Next"
            );
        }
    }
}

void DialogueController::onUpdate() {
    if (!scene || !Engine::isSceneRunning(scene)) {
        return;
    }
    buildUI();
    syncView();
}

void DialogueController::onKeyDown(int key, bool repeat, int mods) {
    (void)mods;
    if (repeat || !scene || !Engine::isSceneRunning(scene)) {
        return;
    }
    if (Engine::getSystemTime() < omc::GameSession::instance().modalInputLockUntil) return;
    auto* ctrl = StoreSceneController::active();
    if (!ctrl || !ctrl->dialogue().isActive()) return;

    auto& dlg = ctrl->dialogue();
    if (dlg.hasChoicesReady()) {
        if (key == D_KEY_UP || key == D_KEY_W) {
            dlg.moveSelection(-1);
        } else if (key == D_KEY_DOWN || key == D_KEY_S) {
            dlg.moveSelection(1);
        } else if (key == D_KEY_1) {
            dlg.chooseOption(0);
        } else if (key == D_KEY_2) {
            dlg.chooseOption(1);
        } else if (key == D_KEY_3) {
            dlg.chooseOption(2);
        } else if (key == D_KEY_4) {
            dlg.chooseOption(3);
        } else if (key == D_KEY_ENTER || key == D_KEY_SPACE || key == D_KEY_E) {
            dlg.chooseOption(dlg.getSelectedChoice());
        }
    } else {
        if (key == D_KEY_SPACE || key == D_KEY_ENTER || key == D_KEY_E) {
            dlg.advance();
        }
    }
}

void DialogueController::onMouseDown(int button, float x, float y, int mods) {
    (void)x;
    (void)y;
    (void)mods;
    if (button != D_MOUSE_BUTTON_1 || !scene || !Engine::isSceneRunning(scene)) {
        return;
    }
    if (Engine::getSystemTime() < omc::GameSession::instance().modalInputLockUntil) return;
    auto* ctrl = StoreSceneController::active();
    if (!ctrl || !ctrl->dialogue().isActive()) return;
    if (!ctrl->dialogue().hasChoicesReady()) {
        ctrl->dialogue().advance();
    }
}
