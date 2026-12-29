#include "aengine/render/material.h"

#include "aengine/asset/asset.h"
#include "aengine/render/material_desc.h"
#include "aengine/render/render_resource_api.h"

namespace aengine::render {

using namespace aengine::asset;

Material::~Material() {
  if (this->resources != nullptr && this->resourceId)
    this->resources->releaseMaterial(this->resourceId);
}

bool Material::create(asset::AssetManager &assetManager,
                      RenderResourceApi &resources,
                      const MaterialDesc &desc) {
  if (this->resources != nullptr && this->resourceId)
    this->resources->releaseMaterial(this->resourceId);

  this->baseColor = desc.baseColor;
  this->state = desc.renderState;

  this->baseColorTexture.reset();
  if (!desc.texturePath.empty())
    this->baseColorTexture =
        assetManager.acquire<Texture>(desc.texturePath);

  MaterialResourceDesc resource;
  resource.vertexShaderPath = assetManager.getPath(desc.vertexPath);
  resource.fragmentShaderPath = assetManager.getPath(desc.fragmentPath);
  resource.baseColor = desc.baseColor;
  if (this->baseColorTexture != nullptr)
    resource.baseColorTexture =
        this->baseColorTexture->getRenderResourceId();
  resource.flipTextureV = desc.flipTextureV;
  resource.textureSRGB = desc.textureSRGB;
  resource.linearFilter = desc.linearFilter;
  resource.repeatTexture = desc.repeatTexture;
  resource.renderState = desc.renderState;

  this->resources = &resources;
  this->resourceId = this->resources->createMaterial(resource);
  if (!this->resourceId) {
    this->resources = nullptr;
    return false;
  }

  return true;
}

} // namespace aengine::render
