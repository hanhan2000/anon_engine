#include "aengine/render/canvas_material.h"

#include "aengine/asset/asset.h"

namespace aengine::render {

bool CanvasMaterial::create(asset::AssetManager &assetManager,
                            const CanvasMaterialDesc &desc) {
  if (desc.fragmentPath.empty())
    return false;

  this->vertexPath = desc.vertexPath.empty()
                         ? std::string{}
                         : assetManager.getPath(desc.vertexPath);
  this->fragmentPath = assetManager.getPath(desc.fragmentPath);
  return true;
}

}
