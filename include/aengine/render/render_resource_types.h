#pragma once

#include "aengine/render/color.h"
#include "aengine/render/render_resource_id.h"
#include "aengine/render/render_state.h"
#include "aengine/rhi/types.h"

#include <string>
#include <vector>

namespace aengine::render {

struct TextureUpload {
  int width = 0;
  int height = 0;
  rhi::TextureFormat format = rhi::TextureFormat::RGBA8;
  std::vector<unsigned char> pixels;
};

struct MaterialResourceDesc {
  std::string vertexShaderPath;
  std::string fragmentShaderPath;
  Color baseColor{Color::WHITE};
  TextureResourceId baseColorTexture;
  bool flipTextureV = false;
  bool textureSRGB = false;
  bool linearFilter = false;
  bool repeatTexture = false;
  RenderState renderState;
};

} // namespace aengine::render
