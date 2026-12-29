#include "aengine/entity/entity3d.h"

#include "aengine/scene/scene.h"

namespace aengine::entity {

void Entity3D::bind(scene::Scene &scene) {
  this->scene = &scene;
  this->attach(scene.getRenderWorld());
  this->onAttach();
}

} // namespace aengine::entity
