#pragma once

#include "aengine/asset/asset_importer.h"
#include "aengine/render/fullscreen_effect.h"

#include <string>
#include <vector>

namespace aengine::render {

class JsonFullscreenEffectImporter final
    : public asset::TypedAssetImporter<FullscreenEffect> {
public:
  std::vector<std::string> getExtensions() const override;

protected:
  bool import(asset::AssetManager &assetManager, const std::string &path,
              FullscreenEffect &effect) const override;
};

}
