#pragma once

#include "aengine/asset/asset.h"
#include "aengine/math/vec.h"
#include "aengine/render/mesh_data.h"
#include "aengine/render/render_resource_id.h"

namespace aengine::render {

class RenderResourceApi;

class Mesh : public asset::Asset {
public:
  static constexpr const char *TYPE_NAME = "mesh";

private:
  RenderResourceApi *resources = nullptr;
  MeshResourceId resourceId;

  math::Vec3 boundsMin;
  math::Vec3 boundsMax;

public:
  Mesh() = default;
  ~Mesh() override;

  Mesh(const Mesh &) = delete;
  Mesh &operator=(const Mesh &) = delete;

  bool create(RenderResourceApi &resources, const MeshData &data);
  void destroy();

  MeshResourceId getRenderResourceId() const { return this->resourceId; }

  const math::Vec3 &getBoundsMin() const { return this->boundsMin; }
  const math::Vec3 &getBoundsMax() const { return this->boundsMax; }

  math::Vec3 getBoundsCenter() const {
    return (this->boundsMin + this->boundsMax) * 0.5f;
  }
};

} // namespace aengine::render
