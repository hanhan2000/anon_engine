#include "aengine/render/mesh.h"

#include "aengine/render/render_resource_api.h"

namespace aengine::render {

using namespace aengine::asset;

Mesh::~Mesh() { this->destroy(); }

bool Mesh::create(RenderResourceApi &resources, const MeshData &data) {
  this->destroy();

  if (data.vertices.empty() || data.indices.empty())
    return false;

  this->resources = &resources;
  this->resourceId = resources.createMesh(data);
  if (!this->resourceId) {
    this->resources = nullptr;
    return false;
  }

  this->boundsMin = data.boundsMin;
  this->boundsMax = data.boundsMax;
  return true;
}

void Mesh::destroy() {
  if (this->resources != nullptr && this->resourceId)
    this->resources->releaseMesh(this->resourceId);

  this->resources = nullptr;
  this->resourceId = {};
  this->boundsMin = {};
  this->boundsMax = {};
}

} // namespace aengine::render
