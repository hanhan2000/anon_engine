#pragma once

#include "aengine/asset/asset_importer.h"
#include "aengine/render/bitmap_font.h"

#include <string>
#include <vector>

namespace aengine::render {

class JsonBitmapFontImporter final
    : public asset::TypedAssetImporter<BitmapFont> {
public:
  std::vector<std::string> getExtensions() const override;

protected:
  bool import(asset::AssetManager &assetManager, const std::string &path,
              BitmapFont &font) const override;
};

} // namespace aengine::render
