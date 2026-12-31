#pragma once

#include "../controllers/CustomerController.h"

namespace omc {

class CustomerManager {
public:
    void init(
        doriax::Scene* scene,
        AudioManager* audio,
        CustomerController::DoorToggleCb doorCb,
        CustomerController::DepartedCb departedCb
    );

    void spawnCustomer(CustomerId id, bool eerieAppearance = false);
    void completeTransaction(bool vanishInstantly = false);
    void spawnStreetlightWaiter();
    void update(float dt);

    bool isCustomerAtCounter() const { return controller.isAtCounter(); }
    bool isCustomerActive() const { return controller.isActive(); }
    CustomerId getActiveCustomerId() const { return controller.getActiveCustomerId(); }

private:
    CustomerController controller;
    AudioManager* audioMgr = nullptr;
};

} // namespace omc
