#include "aengine/render/anti_aliasing_builtin.h"

#include "aengine/render/anti_aliasing_method.h"
#include "aengine/render/anti_aliasing_registry.h"
#include "aengine/render/descriptor_set_arena.h"
#include "aengine/render/render_target.h"
#include "aengine/render/shader.h"
#include "aengine/render/shader_layout.h"
#include "aengine/rhi/command_list.h"
#include "aengine/rhi/device.h"

#include <cstdio>
#include <memory>

namespace aengine::render {

namespace {

class FxaaMethod;

class FxaaPass final : public RenderPass {
private:
  FxaaMethod *method = nullptr;
  RenderGraph::TextureHandle source;
  RenderGraph::TextureHandle target;
  AntiAliasingQuality quality = AntiAliasingQuality::High;

public:
  FxaaPass(FxaaMethod &method, RenderGraph::TextureHandle source,
           RenderGraph::TextureHandle target, AntiAliasingQuality quality)
      : method(&method), source(source), target(target), quality(quality) {}

  void declare(RenderGraph::PassBuilder &builder) override {
    builder.read(this->source, rhi::ResourceState::ShaderRead);
    builder.write(this->target, rhi::ResourceState::RenderTarget);
  }

  void execute(RenderPassContext &context) override;
};

class FxaaMethod final : public AntiAliasingMethod {
private:
  rhi::RenderDevice *device = nullptr;
  Shader shader;
  rhi::PipelineHandle pipeline;
  rhi::BufferHandle quadBuffer;
  bool ready = false;

public:
  ~FxaaMethod() override { this->destroy(); }

  bool create(AntiAliasingMethodInit &init) override;
  void destroy() override;

  RenderGraph::TextureHandle apply(AntiAliasingApplyContext &context) override;

  void record(rhi::CommandList &commandList,
              DescriptorSetArena &descriptorSets,
              const RenderTargetRef &source, const RenderTargetRef &target,
              AntiAliasingQuality quality);
};

bool FxaaMethod::create(AntiAliasingMethodInit &init) {
  this->destroy();
  this->device = &init.device;

  ShaderLayout layout;
  layout.sets.push_back(ShaderSetLayout{{
      descriptorBinding("uColor", 0, rhi::DescriptorType::SampledTexture,
                        rhi::ShaderStageMask::Fragment),
  }});
  layout.pushConstants = rhi::PushConstantRangeDesc{
      .blockName = "PushConstants",
      .stages = rhi::ShaderStageMask::AllGraphics,
      .offset = 0,
      .size = 32,
  };
  if (!this->shader.loadFullscreen(init.device, BuiltinShader::FxaaFragment,
                                   layout)) {
    std::fprintf(stderr, "AntiAliasing: 内置 FXAA shader 加载失败\n");
    this->destroy();
    return false;
  }

  rhi::PipelineDesc pipelineDesc;
  pipelineDesc.shader = this->shader.getHandle();
  pipelineDesc.layout = this->shader.getLayout();
  pipelineDesc.vertexLayout =
      rhi::VertexLayout{
          .bindings = {{0, sizeof(float) * 2,
                        rhi::VertexInputRate::PerVertex}},
          .attributes = {{0, 0, rhi::VertexFormat::Float2, 0}},
      };
  pipelineDesc.topology = rhi::PrimitiveTopology::TriangleStrip;
  pipelineDesc.blend = rhi::BlendMode::None;
  pipelineDesc.cull = rhi::CullMode::None;
  pipelineDesc.depthTest = false;
  pipelineDesc.depthWrite = false;
  pipelineDesc.target.hasColor = true;
  pipelineDesc.target.colorFormat = rhi::TextureFormat::RGBA8;
  pipelineDesc.target.hasDepth = false;
  this->pipeline = init.device.createPipeline(pipelineDesc);

  const float vertices[] = {-1.0f, -1.0f, 1.0f, -1.0f,
                            -1.0f, 1.0f,  1.0f, 1.0f};
  rhi::BufferDesc bufferDesc;
  bufferDesc.size = sizeof(vertices);
  bufferDesc.usage = rhi::BufferUsage::Vertex;
  this->quadBuffer = init.device.createBuffer(bufferDesc, vertices);

  this->ready = this->pipeline && this->quadBuffer;
  if (!this->ready) {
    this->destroy();
    return false;
  }
  return true;
}

void FxaaMethod::destroy() {
  if (this->device != nullptr) {
    if (this->pipeline)
      this->device->destroyPipeline(this->pipeline);
    if (this->quadBuffer)
      this->device->destroyBuffer(this->quadBuffer);
  }
  this->shader.destroy();
  this->device = nullptr;
  this->pipeline = {};
  this->quadBuffer = {};
  this->ready = false;
}

RenderGraph::TextureHandle
FxaaMethod::apply(AntiAliasingApplyContext &context) {
  if (!this->ready || !context.color)
    return context.color;

  const RenderGraph::TextureDesc targetDesc{
      .width = context.width,
      .height = context.height,
      .format = RenderTargetFormat::RGBA8,
      .color = true,
      .depth = false,
      .depthSampled = false,
      .linear = context.linearOutput,
      .samples = 1,
  };
  const RenderGraph::TextureHandle target =
      context.graph.createTexture(targetDesc);
  if (!target)
    return context.color;

  context.graph.addPass(
      "FXAA", std::make_unique<FxaaPass>(*this, context.color, target,
                                         context.quality));
  return target;
}

void FxaaMethod::record(rhi::CommandList &commandList,
                        DescriptorSetArena &descriptorSets,
                        const RenderTargetRef &source,
                        const RenderTargetRef &target,
                        AntiAliasingQuality quality) {
  if (!this->ready || !source.colorTexture || !target.handle ||
      source.width <= 0 || source.height <= 0)
    return;

  rhi::RenderPassDesc passDesc;
  passDesc.target = target.handle;
  passDesc.colorLoad = rhi::LoadOp::Clear;
  passDesc.colorStore = rhi::StoreOp::Store;
  passDesc.colorClear = rhi::ClearColor{0.0f, 0.0f, 0.0f, 0.0f};
  commandList.beginRenderPass(passDesc);
  commandList.bindPipeline(this->pipeline);

  std::uint32_t set = 0;
  std::uint32_t binding = 0;
  if (!this->shader.findBinding("uColor", set, binding) || set != 0) {
    commandList.endRenderPass();
    return;
  }

  rhi::DescriptorSetDesc setDesc;
  setDesc.layout = this->shader.getDescriptorSetLayout(0);
  setDesc.entries.push_back(rhi::DescriptorSetEntry{
      binding, rhi::TextureSamplerBinding{source.colorTexture, source.sampler}});
  const rhi::DescriptorSetHandle descriptorSet =
      descriptorSets.create(setDesc);
  if (!descriptorSet) {
    commandList.endRenderPass();
    return;
  }

  const float params[8] = {
      1.0f / static_cast<float>(source.width),
      1.0f / static_cast<float>(source.height),
      static_cast<float>(static_cast<int>(quality)),
      0.0f,
      0.0f,
      0.0f,
      0.0f,
      0.0f,
  };
  commandList.bindVertexBuffer(0, this->quadBuffer);
  commandList.bindDescriptorSet(0, descriptorSet);
  commandList.pushConstants(rhi::ShaderStageMask::AllGraphics, 0, params,
                            sizeof(params));
  commandList.draw(4);
  commandList.endRenderPass();
}

void FxaaPass::execute(RenderPassContext &context) {
  this->method->record(context.getCommandList(), context.getDescriptorSets(),
                       context.getTarget(this->source),
                       context.getTarget(this->target), this->quality);
}

} // namespace

void registerBuiltinAntiAliasingMethods(AntiAliasingRegistry &registry) {
  const AntiAliasingMethodDesc desc{
      .stage = AntiAliasingStage::FinalImage,
      .requirements = {},
      .disableMsaa = false,
  };
  if (registry.add(
          ANTI_ALIASING_METHOD_FXAA, desc,
          []() -> std::unique_ptr<AntiAliasingMethod> {
            return std::make_unique<FxaaMethod>();
          }))
    return;

  std::fprintf(stderr, "AntiAliasing: 内置 FXAA 注册失败\n");
}

} // namespace aengine::render
