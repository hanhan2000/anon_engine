#pragma once

#include "aengine/asset/asset.h"

#include <string>

namespace aengine::asset {
class AssetManager;
}

namespace aengine::render {

struct CanvasMaterialDesc {
  std::string vertexPath;
  std::string fragmentPath;
};

class CanvasMaterial : public asset::Asset {
public:
  static constexpr const char *TYPE_NAME = "canvas_material";

private:
  std::string vertexPath;
  std::string fragmentPath;

public:
  bool create(asset::AssetManager &assetManager, const CanvasMaterialDesc &desc);

  const std::string &getVertexPath() const { return this->vertexPath; }
  const std::string &getFragmentPath() const { return this->fragmentPath; }
};

}
