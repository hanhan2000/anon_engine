#include "aengine/physics/listeners.h"

#include "aengine/physics/world2d.h"
#include "aengine/physics/world3d.h"

namespace aengine::physics {

PhysicsListener2D::~PhysicsListener2D() {
  if (this->world != nullptr)
    this->world->removeListener(this);
}

PhysicsListener3D::~PhysicsListener3D() {
  if (this->world != nullptr)
    this->world->removeListener(this);
}

} // namespace aengine::physics
