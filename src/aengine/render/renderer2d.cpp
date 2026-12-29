#include "aengine/render/renderer2d.h"

#include "aengine/render/canvas_item.h"
#include "aengine/render/descriptor_set_arena.h"
#include "aengine/render/render_resource_manager.h"
#include "aengine/render/render_target.h"
#include "aengine/rhi/command_list.h"
#include "aengine/rhi/device.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace aengine::render {

namespace {

rhi::PipelineHandle findPipelineVariant(
    const std::unordered_map<std::uint32_t, rhi::PipelineHandle> &pipelines,
    std::uint32_t samples) {
  const auto found = pipelines.find(samples);
  if (found != pipelines.end())
    return found->second;
  const auto base = pipelines.find(1);
  return base != pipelines.end() ? base->second : rhi::PipelineHandle{};
}

} // namespace

CanvasRenderContext makeCanvasRenderContext(const View2D &view,
                                            const PixelRect &destination,
                                            bool pixelSnap,
                                            float snapScale) {
  const View2D snapped = snapView2D(view, pixelSnap, snapScale);
  const float viewWidth = std::max(snapped.size.getX(), 1.0f);
  const float viewHeight = std::max(snapped.size.getY(), 1.0f);
  const float scaleX = destination.width / viewWidth;
  const float scaleY = destination.height / viewHeight;

  CanvasRenderContext context;
  context.transform.scaleX = scaleX;
  context.transform.scaleY = scaleY;
  context.transform.offsetX = destination.x - snapped.position.getX() * scaleX;
  context.transform.offsetY = destination.y - snapped.position.getY() * scaleY;
  context.topLevelTransform.scaleX = scaleX;
  context.topLevelTransform.scaleY = scaleY;
  context.topLevelTransform.offsetX = destination.x;
  context.topLevelTransform.offsetY = destination.y;
  context.clipRect = destination;
  return context;
}

bool Renderer2D::create(rhi::RenderDevice &device) {
  this->destroy();
  this->device = &device;

  ShaderLayout layout;
  layout.sets.push_back(ShaderSetLayout{{
      descriptorBinding("uTexture", 0, rhi::DescriptorType::SampledTexture,
                        rhi::ShaderStageMask::Fragment),
  }});
  layout.pushConstants = rhi::PushConstantRangeDesc{
      .blockName = "PushConstants",
      .stages = rhi::ShaderStageMask::AllGraphics,
      .offset = 0,
      .size = 128,
  };
  if (!this->shader.load(device, BuiltinShader::ComponentVertex,
                         BuiltinShader::ComponentFragment, layout) ||
      !this->silhouetteShader.load(device, BuiltinShader::ComponentVertex,
                                   BuiltinShader::ComponentSilhouetteFragment,
                                   layout)) {
    this->destroy();
    return false;
  }

  rhi::PipelineDesc pipelineDesc;
  pipelineDesc.vertexLayout =
      rhi::VertexLayout{
          .bindings = {{0, sizeof(GpuVertex2D),
                        rhi::VertexInputRate::PerVertex}},
          .attributes =
              {
                  {0, 0, rhi::VertexFormat::Float2, 0},
                  {1, 0, rhi::VertexFormat::Float2, 8},
                  {2, 0, rhi::VertexFormat::Float4, 16},
              },
      };
  pipelineDesc.topology = rhi::PrimitiveTopology::Triangles;
  pipelineDesc.cull = rhi::CullMode::None;
  pipelineDesc.depthTest = false;
  pipelineDesc.depthWrite = false;
  pipelineDesc.target.hasColor = true;
  pipelineDesc.target.colorFormat = rhi::TextureFormat::RGBA8;
  pipelineDesc.target.hasDepth = false;

  const std::uint32_t maxSamples =
      std::max<std::uint32_t>(1, device.getCaps().maxSamples);
  for (std::uint32_t samples = 1; samples <= maxSamples; samples *= 2) {
    pipelineDesc.target.sampleCount = samples;
    BuiltinPipelines pipelines;

    pipelineDesc.blend = rhi::BlendMode::Alpha;
    pipelineDesc.shader = this->shader.getHandle();
    pipelineDesc.layout = this->shader.getLayout();
    pipelines.alpha = device.createPipeline(pipelineDesc);

    pipelineDesc.blend = rhi::BlendMode::PremultipliedAlpha;
    pipelines.premultiplied = device.createPipeline(pipelineDesc);

    pipelineDesc.blend = rhi::BlendMode::Additive;
    pipelines.additive = device.createPipeline(pipelineDesc);

    pipelineDesc.blend = rhi::BlendMode::Alpha;
    pipelineDesc.shader = this->silhouetteShader.getHandle();
    pipelineDesc.layout = this->silhouetteShader.getLayout();
    pipelines.silhouette = device.createPipeline(pipelineDesc);

    this->builtinPipelines.emplace(samples, pipelines);
    if (!pipelines.alpha || !pipelines.premultiplied ||
        !pipelines.additive || !pipelines.silhouette) {
      this->destroy();
      return false;
    }
    if (samples > maxSamples / 2)
      break;
  }

  rhi::BufferDesc vertexDesc;
  vertexDesc.size = MAX_VERTICES * sizeof(GpuVertex2D);
  vertexDesc.usage = rhi::BufferUsage::Vertex;
  vertexDesc.memory = rhi::MemoryAccess::HostVisible;
  rhi::BufferDesc indexDesc;
  indexDesc.size = MAX_INDICES * sizeof(std::uint32_t);
  indexDesc.usage = rhi::BufferUsage::Index;
  indexDesc.memory = rhi::MemoryAccess::HostVisible;
  for (std::size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i) {
    this->vertexBuffers[i] = device.createBuffer(vertexDesc, nullptr);
    this->indexBuffers[i] = device.createBuffer(indexDesc, nullptr);
  }

  const std::uint32_t whitePixel = 0xFFFFFFFFu;
  rhi::TextureDesc whiteDesc;
  whiteDesc.width = 1;
  whiteDesc.height = 1;
  whiteDesc.format = rhi::TextureFormat::RGBA8;
  whiteDesc.usage = rhi::TextureUsage::Sampled;
  this->whiteTexture = device.createTexture(whiteDesc, &whitePixel);

  rhi::SamplerDesc samplerDesc;
  samplerDesc.minFilter = rhi::Filter::Nearest;
  samplerDesc.magFilter = rhi::Filter::Nearest;
  samplerDesc.wrapU = rhi::WrapMode::ClampToEdge;
  samplerDesc.wrapV = rhi::WrapMode::ClampToEdge;
  this->whiteSampler = device.createSampler(samplerDesc);

  if (this->builtinPipelines.empty() || !this->whiteTexture ||
      !this->whiteSampler) {
    this->destroy();
    return false;
  }

  for (std::size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i) {
    if (!this->vertexBuffers[i] || !this->indexBuffers[i]) {
      this->destroy();
      return false;
    }
  }

  return true;
}

void Renderer2D::destroy() {
  if (this->device != nullptr) {
    for (auto &entry : this->builtinPipelines) {
      if (entry.second.alpha)
        this->device->destroyPipeline(entry.second.alpha);
      if (entry.second.premultiplied)
        this->device->destroyPipeline(entry.second.premultiplied);
      if (entry.second.additive)
        this->device->destroyPipeline(entry.second.additive);
      if (entry.second.silhouette)
        this->device->destroyPipeline(entry.second.silhouette);
    }
    for (std::size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i) {
      if (this->vertexBuffers[i])
        this->device->destroyBuffer(this->vertexBuffers[i]);
      if (this->indexBuffers[i])
        this->device->destroyBuffer(this->indexBuffers[i]);
      this->vertexBuffers[i] = {};
      this->indexBuffers[i] = {};
    }
    if (this->whiteTexture)
      this->device->destroyTexture(this->whiteTexture);
    if (this->whiteSampler)
      this->device->destroySampler(this->whiteSampler);
  }

  for (auto &[key, material] : this->customMaterials) {
    if (material == nullptr)
      continue;
    if (this->device != nullptr) {
      for (auto &entry : material->alphaPipelines)
        this->device->destroyPipeline(entry.second);
      for (auto &entry : material->additivePipelines)
        this->device->destroyPipeline(entry.second);
    }
    material->shader.destroy();
  }

  this->customMaterials.clear();
  this->shader.destroy();
  this->silhouetteShader.destroy();
  this->device = nullptr;
  this->builtinPipelines.clear();
  this->whiteTexture = {};
  this->whiteSampler = {};
  this->vertices.clear();
  this->indices.clear();
  this->batches.clear();
}

Renderer2D::CustomPipelineBinding Renderer2D::getCustomMaterialPipeline(
    const std::string &vertexPath, const std::string &fragmentPath,
    BlendMode blendMode, std::uint32_t targetSamples) {
  if (this->device == nullptr || fragmentPath.empty())
    return {};

  const std::string key =
      (vertexPath.empty() ? std::string("<builtin>") : vertexPath) + "\n" +
      fragmentPath + "\n" +
      (blendMode == BlendMode::Additive ? "1" : "0");
  const auto found = this->customMaterials.find(key);
  if (found != this->customMaterials.end()) {
    if (!found->second->valid)
      return {};
    const auto &pipelines =
        blendMode == BlendMode::Additive
            ? found->second->additivePipelines
            : found->second->alphaPipelines;
    const rhi::PipelineHandle pipeline =
        findPipelineVariant(pipelines, targetSamples);
    if (!pipeline)
      return {};
    return CustomPipelineBinding{
        .pipeline = pipeline,
        .setLayout = found->second->shader.getDescriptorSetLayout(0),
    };
  }

  auto material = std::make_unique<CustomMaterialPipeline>();
  ShaderLayout layout;
  layout.sets.push_back(ShaderSetLayout{{
      descriptorBinding("uTexture", 0, rhi::DescriptorType::SampledTexture,
                        rhi::ShaderStageMask::Fragment),
  }});
  layout.pushConstants = rhi::PushConstantRangeDesc{
      .blockName = "PushConstants",
      .stages = rhi::ShaderStageMask::AllGraphics,
      .offset = 0,
      .size = 128,
  };
  const bool loaded =
      vertexPath.empty()
          ? material->shader.load(*this->device, BuiltinShader::CanvasVertex,
                                  fragmentPath, layout)
          : material->shader.load(*this->device, vertexPath, fragmentPath,
                                  layout);
  if (!loaded) {
    this->customMaterials.emplace(key, std::move(material));
    return {};
  }

  rhi::PipelineDesc pipelineDesc;
  pipelineDesc.vertexLayout =
      rhi::VertexLayout{
          .bindings = {{0, sizeof(GpuVertex2D),
                        rhi::VertexInputRate::PerVertex}},
          .attributes =
              {
                  {0, 0, rhi::VertexFormat::Float2, 0},
                  {1, 0, rhi::VertexFormat::Float2, 8},
                  {2, 0, rhi::VertexFormat::Float4, 16},
              },
      };
  pipelineDesc.topology = rhi::PrimitiveTopology::Triangles;
  pipelineDesc.cull = rhi::CullMode::None;
  pipelineDesc.depthTest = false;
  pipelineDesc.depthWrite = false;
  pipelineDesc.target.hasColor = true;
  pipelineDesc.target.colorFormat = rhi::TextureFormat::RGBA8;
  pipelineDesc.target.hasDepth = false;
  pipelineDesc.shader = material->shader.getHandle();
  pipelineDesc.layout = material->shader.getLayout();

  const std::uint32_t maxSamples =
      std::max<std::uint32_t>(1, this->device->getCaps().maxSamples);
  for (std::uint32_t samples = 1; samples <= maxSamples; samples *= 2) {
    pipelineDesc.target.sampleCount = samples;
    pipelineDesc.blend = rhi::BlendMode::Alpha;
    const rhi::PipelineHandle alpha =
        this->device->createPipeline(pipelineDesc);
    if (alpha)
      material->alphaPipelines.emplace(samples, alpha);
    pipelineDesc.blend = rhi::BlendMode::Additive;
    const rhi::PipelineHandle additive =
        this->device->createPipeline(pipelineDesc);
    if (additive)
      material->additivePipelines.emplace(samples, additive);
    if (samples > maxSamples / 2)
      break;
  }
  material->valid = material->alphaPipelines.contains(1) &&
                    material->additivePipelines.contains(1);

  const auto &pipelines =
      blendMode == BlendMode::Additive ? material->additivePipelines
                                       : material->alphaPipelines;
  const rhi::PipelineHandle result =
      material->valid ? findPipelineVariant(pipelines, targetSamples)
                      : rhi::PipelineHandle{};
  const rhi::DescriptorSetLayoutHandle setLayout =
      material->shader.getDescriptorSetLayout(0);
  this->customMaterials.emplace(key, std::move(material));
  return CustomPipelineBinding{.pipeline = result, .setLayout = setLayout};
}

void Renderer2D::resetBatchState() {
  this->vertices.clear();
  this->indices.clear();
  this->batches.clear();
}

void Renderer2D::flushBatchChunk(rhi::CommandList &commandList,
                                 DescriptorSetArena &descriptorSets,
                                 rhi::BufferHandle vertexBuffer,
                                 rhi::BufferHandle indexBuffer,
                                 BlendMode blendMode, int targetWidth,
                                 int targetHeight,
                                 std::uint32_t targetSamples) {
  if (this->vertices.empty() || !vertexBuffer || !indexBuffer)
    return;

  commandList.updateBuffer(vertexBuffer, 0, this->vertices.data(),
                           this->vertices.size() * sizeof(GpuVertex2D));
  commandList.updateBuffer(indexBuffer, 0, this->indices.data(),
                           this->indices.size() * sizeof(std::uint32_t));

  commandList.bindVertexBuffer(0, vertexBuffer);
  commandList.bindIndexBuffer(indexBuffer);

  const BuiltinPipelines *builtins = nullptr;
  const auto pipelineFound = this->builtinPipelines.find(targetSamples);
  if (pipelineFound != this->builtinPipelines.end()) {
    builtins = &pipelineFound->second;
  } else {
    const auto base = this->builtinPipelines.find(1);
    if (base != this->builtinPipelines.end())
      builtins = &base->second;
  }

  for (const Batch2D &batch : this->batches) {
    if (batch.customPipeline)
      commandList.bindPipeline(batch.customPipeline);
    else if (builtins == nullptr)
      continue;
    else if (batch.silhouette)
      commandList.bindPipeline(builtins->silhouette);
    else if (blendMode == BlendMode::Additive)
      commandList.bindPipeline(builtins->additive);
    else
      commandList.bindPipeline(builtins->alpha);

    if (batch.clip.enabled) {
      commandList.enableScissor(batch.clip.x, batch.clip.y, batch.clip.width,
                                batch.clip.height);
    } else {
      commandList.disableScissor();
    }

    rhi::DescriptorSetDesc setDesc;
    setDesc.layout = batch.setLayout;
    setDesc.entries.push_back(rhi::DescriptorSetEntry{
        0, rhi::TextureSamplerBinding{batch.texture, batch.sampler}});
    const rhi::DescriptorSetHandle set = descriptorSets.create(setDesc);
    if (!set)
      continue;

    const float push[8] = {static_cast<float>(targetWidth),
                           static_cast<float>(targetHeight),
                           0.0f,
                           0.0f,
                           batch.materialParams[0],
                           batch.materialParams[1],
                           batch.materialParams[2],
                           batch.materialParams[3]};
    commandList.bindDescriptorSet(0, set);
    commandList.pushConstants(rhi::ShaderStageMask::AllGraphics, 0, push,
                              sizeof(push));
    commandList.drawIndexed(batch.indexCount, batch.indexOffset);
  }

  commandList.disableScissor();
}

void Renderer2D::recordDisplayList(rhi::CommandList &commandList,
                                   DescriptorSetArena &descriptorSets,
                                   const RenderResourceManager &resources,
                                   const CanvasDisplayList &list,
                                   const CanvasRenderContext &context,
                                   int targetWidth, int targetHeight,
                                   std::uint32_t frameSlot,
                                   std::uint32_t targetSamples) {
  if (list.commands.empty())
    return;

  const std::size_t slot = frameSlot % MAX_FRAMES_IN_FLIGHT;
  const rhi::BufferHandle vertexBuffer = this->vertexBuffers[slot];
  const rhi::BufferHandle indexBuffer = this->indexBuffers[slot];
  if (!vertexBuffer || !indexBuffer)
    return;

  const int clipLeftBase = static_cast<int>(std::floor(context.clipRect.x));
  const int clipTopBase = static_cast<int>(std::floor(context.clipRect.y));
  const int clipRightBase =
      static_cast<int>(std::ceil(context.clipRect.x + context.clipRect.width));
  const int clipBottomBase =
      static_cast<int>(std::ceil(context.clipRect.y + context.clipRect.height));

  std::size_t segmentBegin = 0;
  while (segmentBegin < list.commands.size()) {
    const CanvasDrawCommand &first = list.commands[segmentBegin];
    std::size_t segmentEnd = segmentBegin + 1;
    while (segmentEnd < list.commands.size() &&
           list.commands[segmentEnd].layer == first.layer &&
           list.commands[segmentEnd].blend == first.blend) {
      ++segmentEnd;
    }

    std::vector<const CanvasDrawCommand *> order;
    order.reserve(segmentEnd - segmentBegin);
    for (std::size_t i = segmentBegin; i < segmentEnd; ++i)
      order.push_back(&list.commands[i]);
    std::stable_sort(
        order.begin(), order.end(),
        [](const CanvasDrawCommand *a, const CanvasDrawCommand *b) {
          return a->depth > b->depth;
        });

    this->resetBatchState();

    for (const CanvasDrawCommand *command : order) {
      const CanvasTransform &transform =
          command->topLevel ? context.topLevelTransform : context.transform;

      ClipState clip;
      clip.enabled = true;
      clip.x = clipLeftBase;
      clip.y = clipTopBase;
      clip.width = clipRightBase - clipLeftBase;
      clip.height = clipBottomBase - clipTopBase;

      if (command->clipEnabled) {
        const float left =
            command->clip.x * transform.scaleX + transform.offsetX;
        const float top =
            command->clip.y * transform.scaleY + transform.offsetY;
        const float right =
            (command->clip.x + command->clip.width) * transform.scaleX +
            transform.offsetX;
        const float bottom =
            (command->clip.y + command->clip.height) * transform.scaleY +
            transform.offsetY;

        const int itemLeft = static_cast<int>(std::floor(left));
        const int itemTop = static_cast<int>(std::floor(top));
        const int itemRight = static_cast<int>(std::ceil(right));
        const int itemBottom = static_cast<int>(std::ceil(bottom));

        clip.x = std::max(clip.x, itemLeft);
        clip.y = std::max(clip.y, itemTop);
        clip.width = std::min(clipRightBase, itemRight) - clip.x;
        clip.height = std::min(clipBottomBase, itemBottom) - clip.y;
      }

      if (clip.width <= 0 || clip.height <= 0)
        continue;

      if (this->vertices.size() + command->vertexCount > MAX_VERTICES ||
          this->indices.size() + command->indexCount > MAX_INDICES) {
        this->flushBatchChunk(commandList, descriptorSets, vertexBuffer,
                              indexBuffer,
                              first.blend, targetWidth, targetHeight,
                              targetSamples);
        this->resetBatchState();
      }

      rhi::TextureHandle textureHandle = this->whiteTexture;
      rhi::SamplerHandle samplerHandle = this->whiteSampler;
      if (command->texture) {
        const GpuTexture *texture = resources.getTexture(command->texture);
        if (texture != nullptr) {
          textureHandle = texture->texture;
          samplerHandle = texture->sampler;
        }
      }

      CustomPipelineBinding customBinding;
      std::array<float, 4> materialParams{};
      if (!command->silhouette &&
          !command->materialFragmentPath.empty()) {
        customBinding = this->getCustomMaterialPipeline(
            command->materialVertexPath, command->materialFragmentPath,
            command->blend, targetSamples);
        if (customBinding.pipeline)
          materialParams = command->materialParams;
      }
      const rhi::PipelineHandle customPipeline = customBinding.pipeline;
      rhi::DescriptorSetLayoutHandle batchSetLayout =
          this->shader.getDescriptorSetLayout(0);
      if (customPipeline)
        batchSetLayout = customBinding.setLayout;
      else if (command->silhouette)
        batchSetLayout = this->silhouetteShader.getDescriptorSetLayout(0);

      const bool sameBatch =
          !this->batches.empty() &&
          this->batches.back().texture == textureHandle &&
          this->batches.back().sampler == samplerHandle &&
          this->batches.back().depth == command->depth &&
          this->batches.back().silhouette == command->silhouette &&
          this->batches.back().clip == clip &&
          this->batches.back().customPipeline == customPipeline &&
          (!customPipeline ||
           this->batches.back().materialParams == materialParams);
      if (!sameBatch) {
        Batch2D batch;
        batch.texture = textureHandle;
        batch.sampler = samplerHandle;
        batch.indexOffset = static_cast<std::uint32_t>(this->indices.size());
        batch.depth = command->depth;
        batch.silhouette = command->silhouette;
        batch.clip = clip;
        batch.customPipeline = customPipeline;
        batch.setLayout = batchSetLayout;
        batch.materialParams = materialParams;
        this->batches.push_back(batch);
      }

      const std::uint32_t baseVertex =
          static_cast<std::uint32_t>(this->vertices.size());
      for (std::uint32_t i = 0; i < command->vertexCount; ++i) {
        const CanvasVertex &source = list.vertices[command->vertexOffset + i];
        float x = source.position.getX() * transform.scaleX + transform.offsetX;
        float y = source.position.getY() * transform.scaleY + transform.offsetY;
        if (command->snapToRenderTarget) {
          x = std::floor(x);
          y = std::floor(y);
        }
        this->vertices.push_back(GpuVertex2D{
            x,
            y,
            source.u,
            source.v,
            source.color.r,
            source.color.g,
            source.color.b,
            source.color.a,
        });
      }

      for (std::uint32_t i = 0; i < command->indexCount; ++i) {
        const std::uint32_t index = list.indices[command->indexOffset + i];
        this->indices.push_back(baseVertex + (index - command->vertexOffset));
      }

      this->batches.back().indexCount += command->indexCount;
    }

    this->flushBatchChunk(commandList, descriptorSets, vertexBuffer,
                          indexBuffer, first.blend,
                          targetWidth, targetHeight, targetSamples);
    this->resetBatchState();

    segmentBegin = segmentEnd;
  }
}

void Renderer2D::recordTargetRegion(rhi::CommandList &commandList,
                                    DescriptorSetArena &descriptorSets,
                                    const RenderTargetRef &target,
                                    const PixelRect &destination, float u0,
                                    float v0, float u1, float v1,
                                    int targetWidth, int targetHeight,
                                    std::uint32_t frameSlot,
                                    rhi::BlendMode blendMode) {
  if (!target.colorTexture || destination.width <= 0.0f ||
      destination.height <= 0.0f)
    return;

  const std::size_t slot = frameSlot % MAX_FRAMES_IN_FLIGHT;
  const rhi::BufferHandle vertexBuffer = this->vertexBuffers[slot];
  const rhi::BufferHandle indexBuffer = this->indexBuffers[slot];
  if (!vertexBuffer || !indexBuffer)
    return;

  const float x0 = destination.x;
  const float y0 = destination.y;
  const float x1 = destination.x + destination.width;
  const float y1 = destination.y + destination.height;

  const GpuVertex2D vertices[4] = {
      {x0, y0, u0, v0, 1.0f, 1.0f, 1.0f, 1.0f},
      {x1, y0, u1, v0, 1.0f, 1.0f, 1.0f, 1.0f},
      {x1, y1, u1, v1, 1.0f, 1.0f, 1.0f, 1.0f},
      {x0, y1, u0, v1, 1.0f, 1.0f, 1.0f, 1.0f},
  };
  const std::uint32_t indices[6] = {0, 1, 2, 0, 2, 3};

  commandList.updateBuffer(vertexBuffer, 0, vertices, sizeof(vertices));
  commandList.updateBuffer(indexBuffer, 0, indices, sizeof(indices));

  const auto basePipelines = this->builtinPipelines.find(1);
  if (basePipelines == this->builtinPipelines.end())
    return;
  const rhi::PipelineHandle pipeline =
      blendMode == rhi::BlendMode::PremultipliedAlpha
          ? basePipelines->second.premultiplied
          : basePipelines->second.alpha;
  commandList.bindPipeline(pipeline);

  rhi::DescriptorSetDesc setDesc;
  setDesc.layout = this->shader.getDescriptorSetLayout(0);
  const rhi::SamplerHandle sampler =
      target.sampler ? target.sampler : this->whiteSampler;
  setDesc.entries.push_back(rhi::DescriptorSetEntry{
      0, rhi::TextureSamplerBinding{target.colorTexture, sampler}});
  const rhi::DescriptorSetHandle set = descriptorSets.create(setDesc);
  if (!set)
    return;

  const float resolution[8] = {static_cast<float>(targetWidth),
                               static_cast<float>(targetHeight),
                               0.0f,
                               0.0f,
                               0.0f,
                               0.0f,
                               0.0f,
                               0.0f};
  commandList.pushConstants(rhi::ShaderStageMask::AllGraphics, 0, resolution,
                            sizeof(resolution));
  commandList.bindVertexBuffer(0, vertexBuffer);
  commandList.bindIndexBuffer(indexBuffer);
  commandList.disableScissor();
  commandList.bindDescriptorSet(0, set);
  commandList.drawIndexed(6, 0);
}

} // namespace aengine::render
