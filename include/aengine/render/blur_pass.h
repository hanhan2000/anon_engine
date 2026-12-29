#pragma once

#include "aengine/render/render_target.h"
#include "aengine/render/shader.h"
#include "aengine/rhi/types.h"

#include <string>

namespace aengine::rhi {
class RenderDevice;
class CommandList;
}

namespace aengine::render {

struct RenderFeatureInit;
class DescriptorSetArena;

class BlurPass {
private:
  rhi::RenderDevice *device = nullptr;
  Shader shader;
  rhi::PipelineHandle pipeline;
  rhi::BufferHandle vertexBuffer;

public:
  BlurPass() = default;
  ~BlurPass() { this->destroy(); }

  BlurPass(const BlurPass &) = delete;
  BlurPass &operator=(const BlurPass &) = delete;

  bool create(rhi::RenderDevice &device, const std::string &assetRoot);
  bool create(RenderFeatureInit &init);
  void destroy();

  void record(rhi::CommandList &commandList,
              DescriptorSetArena &descriptorSets,
              const RenderTargetRef &source, const RenderTargetRef &target,
              bool horizontal) const;
};

} // namespace aengine::render
