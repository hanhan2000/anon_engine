#pragma once

#include "aengine/render/shader_layout.h"
#include "aengine/rhi/types.h"

#include <memory>
#include <string>
#include <vector>

namespace aengine::render {

struct ShaderSource {
  std::string vertex;
  std::string fragment;
};

class ShaderCompiler {
public:
  virtual ~ShaderCompiler() = default;

  virtual bool compile(rhi::Backend backend, const ShaderSource &source,
                       const ShaderLayout *layout,
                       std::vector<rhi::ShaderStageDesc> &stages) const = 0;
};

std::unique_ptr<ShaderCompiler> createShaderCompiler();

} // namespace aengine::render
