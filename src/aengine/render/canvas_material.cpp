#include "aengine/render/canvas_material.h"

#include "aengine/asset/asset.h"

namespace aengine::render {

bool CanvasMaterial::create(asset::AssetManager &assetManager,
                            const CanvasMaterialDesc &desc) {
  if (desc.fragmentPath.empty())
    return false;

  const std::string vertexPath =
      desc.vertexPath.empty() ? "shaders/canvas.vert" : desc.vertexPath;
  this->vertexPath = assetManager.getPath(vertexPath);
  this->fragmentPath = assetManager.getPath(desc.fragmentPath);
  return true;
}

}
