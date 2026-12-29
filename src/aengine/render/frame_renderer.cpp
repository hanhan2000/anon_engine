#include "aengine/render/frame_renderer.h"

#include "aengine/render/anti_aliasing_builtin.h"
#include "aengine/render/default_pipeline.h"
#include "aengine/render/default_view_renderer.h"
#include "aengine/render/render_frame.h"
#include "aengine/render/render_resource_manager.h"
#include "aengine/render/render_target_pool.h"
#include "aengine/rhi/command_list.h"
#include "aengine/rhi/device.h"

#include <cstdio>
#include <utility>

namespace aengine::render {

bool FrameRenderer::create(rhi::RenderDevice &device,
                           const std::string &assetRoot) {
  this->destroy();
  this->device = &device;
  this->assetRoot = assetRoot;
  registerBuiltinAntiAliasingMethods(this->antiAliasing);

  for (DescriptorSetArena &arena : this->descriptorSets)
    arena.initialize(device);

  if (!this->renderer2D.create(device) ||
      !this->renderer3D.create(device) ||
      !this->fullscreenEffects.create(device)) {
    this->destroy();
    return false;
  }

  auto viewRenderer = std::make_unique<DefaultViewRenderer>();
  ViewRendererInit viewRendererInit{device, assetRoot, this->antiAliasing};
  if (!viewRenderer->create(viewRendererInit)) {
    viewRenderer->destroy();
    this->destroy();
    return false;
  }
  this->viewRenderers.setDefault(std::move(viewRenderer));

  auto pipeline = std::make_unique<DefaultRenderPipeline>();
  RenderPipelineInit pipelineInit{
      .device = device,
      .assetRoot = assetRoot,
      .renderer2D = this->renderer2D,
      .renderer3D = this->renderer3D,
      .fullscreenEffects = this->fullscreenEffects,
      .viewRenderers = this->viewRenderers,
  };
  if (!pipeline->create(pipelineInit)) {
    pipeline->destroy();
    this->destroy();
    return false;
  }

  this->defaultPipeline = std::move(pipeline);
  this->activePipeline = this->defaultPipeline.get();
  return true;
}

void FrameRenderer::destroy() {
  this->activePipeline = nullptr;

  for (DescriptorSetArena &arena : this->descriptorSets)
    arena.reset();

  for (auto &entry : this->pipelines) {
    if (entry.second != nullptr)
      entry.second->destroy();
  }
  this->pipelines.clear();

  if (this->defaultPipeline != nullptr)
    this->defaultPipeline->destroy();
  this->defaultPipeline.reset();

  this->viewRenderers.destroyAll();
  this->antiAliasing.clear();
  this->fullscreenEffects.destroy();
  this->renderer3D.destroy();
  this->renderer2D.destroy();
  this->device = nullptr;
  this->assetRoot.clear();
}

void FrameRenderer::registerAntiAliasingMethod(
    std::string name, AntiAliasingMethodDesc desc,
    AntiAliasingMethodFactory factory) {
  if (this->device == nullptr || name.empty() || !factory)
    return;

  const std::string label = name;
  if (this->antiAliasing.add(std::move(name), desc, std::move(factory)))
    return;

  std::fprintf(stderr, "AntiAliasing: 方法注册失败: %s\n", label.c_str());
}

void FrameRenderer::registerViewRenderer(ViewRendererId id,
                                         const std::string &name,
                                         ViewRendererFactory factory) {
  if (this->device == nullptr || !id || !factory)
    return;

  std::unique_ptr<ViewRenderer> renderer = factory();
  if (renderer == nullptr) {
    std::fprintf(stderr, "ViewRenderer 创建失败: %s\n", name.c_str());
    return;
  }

  ViewRendererInit init{*this->device, this->assetRoot, this->antiAliasing};
  if (!renderer->create(init)) {
    renderer->destroy();
    std::fprintf(stderr, "ViewRenderer 初始化失败: %s\n", name.c_str());
    return;
  }

  this->viewRenderers.add(id, std::move(renderer));
}

void FrameRenderer::registerRenderPipeline(RenderPipelineId id,
                                           const std::string &name,
                                           RenderPipelineFactory factory) {
  if (this->device == nullptr || !id || !factory)
    return;

  std::unique_ptr<RenderPipeline> pipeline = factory();
  if (pipeline == nullptr) {
    std::fprintf(stderr, "RenderPipeline 创建失败: %s\n", name.c_str());
    return;
  }

  RenderPipelineInit init{
      .device = *this->device,
      .assetRoot = this->assetRoot,
      .renderer2D = this->renderer2D,
      .renderer3D = this->renderer3D,
      .fullscreenEffects = this->fullscreenEffects,
      .viewRenderers = this->viewRenderers,
  };
  if (!pipeline->create(init)) {
    pipeline->destroy();
    std::fprintf(stderr, "RenderPipeline 初始化失败: %s\n", name.c_str());
    return;
  }

  this->pipelines.insert_or_assign(id.id, std::move(pipeline));
}

void FrameRenderer::setRenderPipeline(RenderPipelineId id) {
  if (!id) {
    this->activePipeline = this->defaultPipeline.get();
    return;
  }

  const auto found = this->pipelines.find(id.id);
  if (found == this->pipelines.end()) {
    std::fprintf(stderr, "RenderPipeline 未注册: %u\n", id.id);
    this->activePipeline = this->defaultPipeline.get();
    return;
  }

  this->activePipeline = found->second.get();
}

void FrameRenderer::renderFrame(const RenderFramePacket &frame,
                                rhi::CommandList &commandList,
                                const RenderTargetRef &output,
                                const RenderResourceManager &resources,
                                RenderTargetPool &targetPool,
                                std::uint64_t frameSerial,
                                std::uint32_t frameSlot) {
  if (this->activePipeline == nullptr)
    return;

  DescriptorSetArena &descriptorSets =
      this->descriptorSets[frameSlot % MAX_FRAMES_IN_FLIGHT];
  descriptorSets.reset();
  this->graph.beginFrame(*this->device, targetPool, frameSerial,
                         &descriptorSets);

  const RenderGraph::TextureHandle outputHandle =
      this->graph.importTexture(output, RenderGraph::TextureDesc{
                                            .width = output.width,
                                            .height = output.height,
                                            .format = RenderTargetFormat::RGBA8,
                                            .color = true,
                                            .depth = false,
                                            .depthSampled = false,
                                            .linear = false,
                                        });

  this->fullscreenEffects.beginFrame(frameSlot);

  RenderPipelineContext context{
      .graph = this->graph,
      .output = outputHandle,
      .outputWidth = output.width,
      .outputHeight = output.height,
      .frame = frame,
      .resourceManager = resources,
      .renderer2D = this->renderer2D,
      .renderer3D = this->renderer3D,
      .fullscreenEffects = this->fullscreenEffects,
      .viewRenderers = this->viewRenderers,
      .frameSerial = frameSerial,
      .frameSlot = frameSlot,
  };
  this->activePipeline->renderFrame(context);

  this->graph.compile();
  this->graph.execute(commandList, frame);
  this->graph.endFrame();
}

}
