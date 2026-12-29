#pragma once

#include "aengine/render/parameter.h"
#include "aengine/render/screen_effect.h"
#include "aengine/render/shader.h"
#include "aengine/rhi/reflection.h"
#include "aengine/rhi/types.h"

#include <memory>
#include <vector>

namespace aengine::render {

struct ScreenEffect::Impl {
  rhi::RenderDevice *device = nullptr;
  Shader shader;
  rhi::PipelineHandle pipeline{};
  rhi::BufferHandle quadBuffer{};
  std::vector<rhi::ShaderTextureBinding> textures;
  std::vector<rhi::TextureHandle> fixedTextures;
  std::vector<rhi::SamplerHandle> fixedSamplers;
  std::shared_ptr<const ParameterLayout> parameterLayout;

  void destroy();
};

} // namespace aengine::render
