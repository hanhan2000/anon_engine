#include "aengine/render/mesh_instance.h"

#include "aengine/render/render_world.h"

namespace aengine::render {

MeshInstance::~MeshInstance() { this->detach(); }

void MeshInstance::attach(RenderWorld &space) {
  if (this->space == &space)
    return;

  this->detach();
  this->space = &space;
  space.addMeshInstance(this);
}

void MeshInstance::detach() {
  if (this->space == nullptr)
    return;

  this->space->removeMeshInstance(this);
  this->space = nullptr;
}

} // namespace aengine::render
