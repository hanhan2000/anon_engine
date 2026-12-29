#pragma once

#include "aengine/math/vec.h"
#include "aengine/render/mesh_data.h"
#include "aengine/render/render_resource_types.h"
#include "aengine/render/render_resource_id.h"
#include "aengine/render/render_state.h"
#include "aengine/render/shader.h"
#include "aengine/rhi/device.h"

#include <cstdint>
#include <memory>
#include <unordered_map>

namespace aengine::render {

struct GpuTexture {
  rhi::TextureHandle texture;
  rhi::SamplerHandle sampler;
  int width = 0;
  int height = 0;
  bool valid = false;
};

struct GpuMesh {
  rhi::BufferHandle vertexBuffer;
  rhi::BufferHandle indexBuffer;
  std::uint32_t indexCount = 0;
  math::Vec3 boundsMin;
  math::Vec3 boundsMax;
  bool valid = false;
};

struct GpuMaterial {
  Shader shader;
  rhi::PipelineHandle pipeline;
  std::unordered_map<std::uint32_t, rhi::PipelineHandle> pipelines;
  rhi::BufferHandle uniformBuffer;
  rhi::SamplerHandle sampler;
  TextureResourceId baseColorTexture;
  RenderState state;
  bool valid = false;
};

// RenderThread 独占访问。
class RenderResourceManager {
private:
  rhi::RenderDevice *device = nullptr;
  std::unordered_map<std::uint32_t, GpuTexture> textures;
  std::unordered_map<std::uint32_t, GpuMesh> meshes;
  std::unordered_map<std::uint32_t, std::unique_ptr<GpuMaterial>> materials;

  void destroyMaterial(GpuMaterial &material);

public:
  RenderResourceManager() = default;
  ~RenderResourceManager() { this->shutdown(); }

  RenderResourceManager(const RenderResourceManager &) = delete;
  RenderResourceManager &operator=(const RenderResourceManager &) = delete;

  void initialize(rhi::RenderDevice &device);
  void shutdown();

  void createTexture(TextureResourceId id, const TextureUpload &upload,
                     const rhi::SamplerDesc &sampler);
  void updateTextureSampler(TextureResourceId id,
                            const rhi::SamplerDesc &sampler);
  void destroyTexture(TextureResourceId id);

  void createMesh(MeshResourceId id, const MeshData &data);
  void destroyMesh(MeshResourceId id);

  void createMaterial(MaterialResourceId id,
                      const MaterialResourceDesc &desc);
  void destroyMaterial(MaterialResourceId id);

  const GpuTexture *getTexture(TextureResourceId id) const;
  const GpuMesh *getMesh(MeshResourceId id) const;
  const GpuMaterial *getMaterial(MaterialResourceId id) const;
};

} // namespace aengine::render
