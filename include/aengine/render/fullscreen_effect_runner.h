#pragma once

#include "aengine/render/fullscreen_effect.h"
#include "aengine/render/render_graph.h"
#include "aengine/render/render_resources.h"

#include <cstdint>
#include <memory>
#include <vector>

namespace aengine::rhi {
class RenderDevice;
}

namespace aengine::render {

struct RenderViewContext;

class FullscreenEffectRunner {
private:
  struct Impl;
  std::unique_ptr<Impl> impl;

public:
  FullscreenEffectRunner();
  ~FullscreenEffectRunner();

  FullscreenEffectRunner(const FullscreenEffectRunner &) = delete;
  FullscreenEffectRunner &operator=(const FullscreenEffectRunner &) = delete;

  bool create(rhi::RenderDevice &device, const std::string &assetRoot);
  void destroy();
  void beginFrame(std::uint32_t frameSlot);

  RenderGraph::TextureHandle apply(
      RenderViewContext &view, RenderGraph::TextureHandle input,
      const std::vector<FullscreenEffectInstance> &effects,
      const RenderResources &resources);
};

}
