#pragma once

#include "aengine/render/anti_aliasing.h"
#include "aengine/render/anti_aliasing_method.h"
#include "aengine/render/anti_aliasing_registry.h"
#include "aengine/render/render_graph.h"

#include <cstdint>
#include <memory>
#include <string>

namespace aengine::rhi {
class RenderDevice;
}

namespace aengine::render {

struct AntiAliasingPlan {
  std::uint32_t msaaSamples = 1;
  AntiAliasingMethod *method = nullptr;
  AntiAliasingStage stage = AntiAliasingStage::FinalImage;
  AntiAliasingQuality quality = AntiAliasingQuality::High;
  bool fallback = false;
};

// 负责方法选择、设备能力收敛、条件检查和降级。
// 独立于 Scene / RenderWorld，自定义 ViewRenderer 也可以直接使用。
class AntiAliasingPipeline {
private:
  struct Impl;
  std::unique_ptr<Impl> impl;

public:
  AntiAliasingPipeline();
  ~AntiAliasingPipeline();

  AntiAliasingPipeline(const AntiAliasingPipeline &) = delete;
  AntiAliasingPipeline &operator=(const AntiAliasingPipeline &) = delete;

  bool create(rhi::RenderDevice &device, AntiAliasingRegistry &registry,
              const std::string &assetRoot);
  void destroy();

  AntiAliasingPlan plan(const AntiAliasingConfig &config,
                        const AntiAliasingContextInfo &info = {});

  RenderGraph::TextureHandle apply(AntiAliasingStage stage,
                                   const AntiAliasingPlan &plan,
                                   AntiAliasingApplyContext &context);
};

} // namespace aengine::render
