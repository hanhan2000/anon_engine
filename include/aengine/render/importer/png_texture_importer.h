#pragma once

#include "aengine/asset/asset_importer.h"
#include "aengine/render/texture.h"

#include <string>
#include <vector>

namespace aengine::render {

class PngTextureImporter final : public asset::TypedAssetImporter<Texture> {
private:
  RenderResourceApi &resources;

public:
  explicit PngTextureImporter(RenderResourceApi &resources)
      : resources(resources) {}

  std::vector<std::string> getExtensions() const override;

protected:
  bool import(asset::AssetManager &assetManager, const std::string &path,
              Texture &texture) const override;
};

} // namespace aengine::render
