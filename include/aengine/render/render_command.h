#pragma once

#include "aengine/render/anti_aliasing_method.h"
#include "aengine/render/render_frame.h"
#include "aengine/render/render_pipeline.h"
#include "aengine/render/render_resource_types.h"
#include "aengine/render/mesh_data.h"
#include "aengine/render/view_renderer.h"
#include "aengine/rhi/types.h"

#include <string>
#include <variant>

namespace aengine::render {

struct CreateTextureCommand {
  TextureResourceId id;
  TextureUpload upload;
  rhi::SamplerDesc sampler;
};

struct UpdateTextureSamplerCommand {
  TextureResourceId id;
  rhi::SamplerDesc sampler;
};

struct DestroyTextureCommand {
  TextureResourceId id;
};

struct CreateMeshCommand {
  MeshResourceId id;
  MeshData data;
};

struct DestroyMeshCommand {
  MeshResourceId id;
};

struct CreateMaterialCommand {
  MaterialResourceId id;
  MaterialResourceDesc desc;
};

struct DestroyMaterialCommand {
  MaterialResourceId id;
};

struct RegisterViewRendererCommand {
  ViewRendererId id;
  std::string name;
  ViewRendererFactory factory;
};

struct RegisterRenderPipelineCommand {
  RenderPipelineId id;
  std::string name;
  RenderPipelineFactory factory;
};

struct RegisterAntiAliasingMethodCommand {
  std::string name;
  AntiAliasingMethodDesc desc;
  AntiAliasingMethodFactory factory;
};

struct SetRenderPipelineCommand {
  RenderPipelineId pipeline;
};

struct RenderFrameCommand {
  RenderFramePacket packet;
};

struct ResizeSwapChainCommand {
  int width = 0;
  int height = 0;
};

using RenderCommand = std::variant<
    CreateTextureCommand,
    UpdateTextureSamplerCommand,
    DestroyTextureCommand,
    CreateMeshCommand,
    DestroyMeshCommand,
    CreateMaterialCommand,
    DestroyMaterialCommand,
    RegisterViewRendererCommand,
    RegisterRenderPipelineCommand,
    RegisterAntiAliasingMethodCommand,
    SetRenderPipelineCommand,
    RenderFrameCommand,
    ResizeSwapChainCommand>;

} // namespace aengine::render
