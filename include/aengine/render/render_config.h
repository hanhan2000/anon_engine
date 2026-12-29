#pragma once

#include "aengine/rhi/types.h"

namespace aengine::render {

struct RenderConfig {
  rhi::Backend backend = rhi::Backend::OpenGL;
  bool vsync = true;
};

} // namespace aengine::render
