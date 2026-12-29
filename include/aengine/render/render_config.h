#pragma once

#include "aengine/render/anti_aliasing.h"
#include "aengine/rhi/types.h"

namespace aengine::render {

struct RenderConfig {
  rhi::Backend backend = rhi::Backend::OpenGL;
  bool vsync = true;
  AntiAliasingConfig antiAliasing;
};

} // namespace aengine::render
