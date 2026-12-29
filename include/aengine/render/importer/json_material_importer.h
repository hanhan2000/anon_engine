#pragma once

#include "aengine/asset/asset_importer.h"
#include "aengine/render/material.h"

#include <string>
#include <vector>

namespace aengine::render {

class JsonMaterialImporter final : public asset::TypedAssetImporter<Material> {
private:
  RenderResourceApi &resources;

public:
  explicit JsonMaterialImporter(RenderResourceApi &resources)
      : resources(resources) {}

  std::vector<std::string> getExtensions() const override;

protected:
  bool import(asset::AssetManager &assetManager, const std::string &path,
              Material &material) const override;
};

} // namespace aengine::render
