#include "aengine/physics/collider3d.h"

#include "aengine/physics/body3d.h"

namespace aengine::physics {

using namespace aengine::core;
using namespace aengine::math;

Collider3D::Collider3D(Shape3DPtr shape) : shape(std::move(shape)) {}

void Collider3D::notifyChanged() {
  if (this->owner != nullptr)
    this->owner->markDirty();
}

void Collider3D::setShape(Shape3DPtr shape) {
  this->shape = std::move(shape);
  this->notifyChanged();
}

void Collider3D::setOffset(const Vec3 &offset) {
  this->offset = offset;
  this->notifyChanged();
}

void Collider3D::setRotation(const Quat &rotation) {
  this->rotation = rotation;
  this->notifyChanged();
}

Transform3D
Collider3D::getWorldTransform(const Transform3D &bodyTransform) const {
  const Quat bodyRotation = bodyTransform.getRotation();
  Transform3D result;
  result.setPosition(bodyTransform.getPosition() +
                     bodyRotation.rotate(this->offset));
  result.setRotation(bodyRotation * this->rotation);
  return result;
}

} // namespace aengine::physics
