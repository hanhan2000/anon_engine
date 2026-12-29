#pragma once

#include "aengine/math/mat3.h"
#include "aengine/math/mat4.h"
#include "aengine/render/lighting.h"
#include "aengine/render/render_constants.h"
#include "aengine/render/render_frame.h"
#include "aengine/render/render_target.h"
#include "aengine/render/render_view.h"
#include "aengine/render/shader.h"
#include "aengine/rhi/types.h"

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace aengine::rhi {
class RenderDevice;
class CommandList;
}

namespace aengine::render {

class DescriptorSetArena;
class RenderResourceManager;
struct GpuMesh;
struct GpuMaterial;

class Renderer3D {
public:
  struct DrawItem {
    const GpuMesh *mesh = nullptr;
    const GpuMaterial *material = nullptr;
    math::Mat4 model;
    math::Mat3 normal;
    math::Vec3 worldCenter;
    float viewDepth = 0.0f;
    bool castShadow = true;
  };

  struct FrameData {
    std::vector<DrawItem> items;
    View3D view;
    RenderLighting lighting;
    math::Vec3 background{0.004f, 0.005f, 0.008f};
    bool shadowEnabled = false;
    math::Mat4 lightSpaceMatrix;
    std::uint32_t frameSlot = 0;
  };

private:
  struct FrameUniforms {
    math::Mat4 viewProjection;
    math::Mat4 lightSpaceMatrix;
    float cameraPosition[4] = {};
    float ambientColor[4] = {};
    float lightDirections[MAX_DIRECTIONAL_LIGHTS][4] = {};
    float lightColors[MAX_DIRECTIONAL_LIGHTS][4] = {};
    float params[4] = {};
  };

  struct ObjectPushConstants {
    math::Mat4 model;
    math::Mat4 normalMatrix;
  };

  rhi::RenderDevice *device = nullptr;
  Shader shadowShader;
  rhi::PipelineHandle shadowPipeline;
  std::array<rhi::BufferHandle, MAX_FRAMES_IN_FLIGHT> frameUniformBuffers{};
  rhi::TextureHandle fallbackTexture;
  rhi::SamplerHandle fallbackSampler;

  bool computeLightSpace(FrameData &frame) const;
  void uploadFrameUniforms(rhi::CommandList &commandList,
                           const FrameData &frame) const;
  void drawMesh(rhi::CommandList &commandList, const DrawItem &item) const;

public:
  bool create(rhi::RenderDevice &device, const std::string &assetRoot);
  void destroy();

  bool prepareFrame(const ViewPacket &view, const RenderGroupPacket &group,
                    const WorldPacket &world,
                    const RenderResourceManager &resources,
                    std::uint32_t frameSlot, FrameData &out) const;

  void recordShadowPass(rhi::CommandList &commandList,
                        DescriptorSetArena &descriptorSets,
                        const FrameData &frame,
                        const RenderTargetRef &shadowTarget) const;

  void recordForwardPass(rhi::CommandList &commandList,
                         DescriptorSetArena &descriptorSets,
                         const FrameData &frame,
                         const RenderTargetRef &target,
                         const RenderTargetRef *shadowTarget,
                         const RenderResourceManager &resources) const;
};

} // namespace aengine::render
