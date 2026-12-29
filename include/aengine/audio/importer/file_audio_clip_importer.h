#pragma once

#include "aengine/asset/asset_importer.h"
#include "aengine/audio/audio_clip.h"

#include <string>
#include <vector>

namespace aengine::audio {

class FileAudioClipImporter final
    : public asset::TypedAssetImporter<AudioClip> {
public:
  std::vector<std::string> getExtensions() const override;

protected:
  bool import(asset::AssetManager &assetManager, const std::string &path,
              AudioClip &clip) const override;
};

} // namespace aengine::audio
