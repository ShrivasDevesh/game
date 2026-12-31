#include "InteractableObject.h"

namespace omc {

InteractableObject::InteractableObject(
    InteractableId id,
    const std::string& name,
    float x,
    float promptY,
    float radius,
    doriax::Entity visualEntity
)
    : id(id), name(name), posX(x), promptY(promptY), radius(radius), visualEntity(visualEntity) {}

} // namespace omc
