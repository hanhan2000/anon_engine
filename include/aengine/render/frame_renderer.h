#pragma once

#include "aengine/render/anti_aliasing_registry.h"
#include "aengine/render/descriptor_set_arena.h"
#include "aengine/render/fullscreen_effect_runner.h"
#include "aengine/render/render_graph.h"
#include "aengine/render/render_pipeline.h"
#include "aengine/render/renderer2d.h"
#include "aengine/render/renderer3d.h"
#include "aengine/render/view_renderer.h"

#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>

namespace aengine::rhi {
class RenderDevice;
class CommandList;
}

namespace aengine::render {

class RenderResourceManager;

class FrameRenderer {
private:
  rhi::RenderDevice *device = nullptr;
  std::string assetRoot;
  Renderer2D renderer2D;
  Renderer3D renderer3D;
  FullscreenEffectRunner fullscreenEffects;
  AntiAliasingRegistry antiAliasing;
  ViewRendererRegistry viewRenderers;
  std::array<DescriptorSetArena, MAX_FRAMES_IN_FLIGHT> descriptorSets{};
  RenderGraph graph;
  std::unique_ptr<RenderPipeline> defaultPipeline;
  std::unordered_map<std::uint32_t, std::unique_ptr<RenderPipeline>>
      pipelines;
  RenderPipeline *activePipeline = nullptr;

public:
  bool create(rhi::RenderDevice &device, const std::string &assetRoot);
  void destroy();

  // 在渲染线程注册抗锯齿方法；内置方法在 create 时预先注册。
  void registerAntiAliasingMethod(std::string name,
                                  AntiAliasingMethodDesc desc,
                                  AntiAliasingMethodFactory factory);
  void registerViewRenderer(ViewRendererId id, const std::string &name,
                            ViewRendererFactory factory);
  void registerRenderPipeline(RenderPipelineId id, const std::string &name,
                              RenderPipelineFactory factory);
  void setRenderPipeline(RenderPipelineId id);

  void renderFrame(const RenderFramePacket &frame,
                   rhi::CommandList &commandList,
                   const RenderTargetRef &output,
                   const RenderResourceManager &resources,
                   RenderTargetPool &targetPool, std::uint64_t frameSerial,
                   std::uint32_t frameSlot);
};

}
