#include "CustomerManager.h"
#include "AudioManager.h"
#include "GameSession.h"

namespace omc {

void CustomerManager::init(
    doriax::Scene* scene,
    AudioManager* audio,
    CustomerController::DoorToggleCb doorCb,
    CustomerController::DepartedCb departedCb
) {
    audioMgr = audio;
    controller.init(scene, audio, std::move(doorCb), std::move(departedCb));
}

void CustomerManager::spawnCustomer(CustomerId id, bool eerieAppearance) {
    if (controller.isActive()) {
        return;
    }
    controller.spawn(id, eerieAppearance);
}

void CustomerManager::completeTransaction(bool vanishInstantly) {
    if (audioMgr) {
        audioMgr->playRegisterBeep();
    }
    if (GameSession::instance().activeCustomer == CustomerId::MYSTERIOUS_MAN) {
        GameSession::instance().waterPurchasesCount += 1;
    }
    controller.startExit(vanishInstantly);
}

void CustomerManager::spawnStreetlightWaiter() {
    controller.placeEscapeFigureAtStreetlight();
}

void CustomerManager::update(float dt) {
    controller.update(dt);
}

} // namespace omc
