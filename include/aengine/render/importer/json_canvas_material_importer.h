#pragma once

#include "aengine/asset/asset_importer.h"
#include "aengine/render/canvas_material.h"

#include <string>
#include <vector>

namespace aengine::render {

class JsonCanvasMaterialImporter final
    : public asset::TypedAssetImporter<CanvasMaterial> {
public:
  std::vector<std::string> getExtensions() const override;

protected:
  bool import(asset::AssetManager &assetManager, const std::string &path,
              CanvasMaterial &material) const override;
};

}
