#pragma once

#include "aengine/math/vec.h"
#include "aengine/render/post_process.h"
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

class CompositePass {
private:
  rhi::RenderDevice *device = nullptr;
  Shader shader;
  rhi::PipelineHandle pipeline;
  rhi::BufferHandle vertexBuffer;

public:
  CompositePass() = default;
  ~CompositePass() { this->destroy(); }

  CompositePass(const CompositePass &) = delete;
  CompositePass &operator=(const CompositePass &) = delete;

  bool create(rhi::RenderDevice &device, const std::string &assetRoot);
  void destroy();

  void record(rhi::CommandList &commandList,
              DescriptorSetArena &descriptorSets,
              const RenderTargetRef &finalTarget,
              const RenderTargetRef *scene3D,
              const RenderTargetRef *canvas2D,
              const RenderTargetRef *glow,
              const math::Vec3 &background,
              const PostProcessConfig &postProcess) const;
};

} // namespace aengine::render
