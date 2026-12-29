#pragma once

#include "aengine/render/color.h"
#include "aengine/render/render_state.h"

#include <string>

namespace aengine::render {

struct MaterialDesc {
  std::string vertexPath;
  std::string fragmentPath;
  Color baseColor{Color::WHITE};
  std::string texturePath;
  bool flipTextureV = false;
  bool textureSRGB = false;
  bool linearFilter = false;
  bool repeatTexture = false;
  RenderState renderState;
};

} // namespace aengine::render
