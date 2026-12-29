#pragma once

#include "aengine/entity/entity.h"
#include "aengine/render/mesh_instance.h"

namespace aengine::entity {

class Entity3D : public Entity, public render::MeshInstance {
private:
  void bind(scene::Scene &scene) override;

public:
  Entity3D() = default;
  ~Entity3D() override = default;
};

} // namespace aengine::entity
