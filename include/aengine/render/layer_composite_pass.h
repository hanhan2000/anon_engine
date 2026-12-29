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

class DescriptorSetArena;

// 把层的预乘 alpha 结果合成到当前 View 画面。
class LayerCompositePass {
private:
  rhi::RenderDevice *device = nullptr;
  Shader shader;
  rhi::PipelineHandle pipeline;
  rhi::BufferHandle vertexBuffer;

public:
  LayerCompositePass() = default;
  ~LayerCompositePass() { this->destroy(); }

  LayerCompositePass(const LayerCompositePass &) = delete;
  LayerCompositePass &operator=(const LayerCompositePass &) = delete;

  bool create(rhi::RenderDevice &device, const std::string &assetRoot);
  void destroy();

  void record(rhi::CommandList &commandList,
              DescriptorSetArena &descriptorSets,
              const RenderTargetRef &base, const RenderTargetRef &layer,
              const RenderTargetRef &target) const;
};

} // namespace aengine::render
