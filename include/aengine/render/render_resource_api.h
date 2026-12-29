#pragma once

#include "aengine/render/mesh_data.h"
#include "aengine/render/render_resource_id.h"
#include "aengine/render/render_resource_types.h"
#include "aengine/rhi/types.h"

namespace aengine::render {

// 游戏线程可调用的渲染资源接口。
// 实现负责把资源创建/销毁请求投递到 RenderThread，不直接访问 RHI。
class RenderResourceApi {
public:
  virtual ~RenderResourceApi() = default;

  virtual TextureResourceId createTexture(
      TextureUpload upload, const rhi::SamplerDesc &sampler) = 0;
  virtual void updateTextureSampler(TextureResourceId resource,
                                    const rhi::SamplerDesc &sampler) = 0;
  virtual void releaseTexture(TextureResourceId resource) = 0;

  virtual MeshResourceId createMesh(MeshData data) = 0;
  virtual void releaseMesh(MeshResourceId resource) = 0;

  virtual MaterialResourceId
  createMaterial(MaterialResourceDesc desc) = 0;
  virtual void releaseMaterial(MaterialResourceId resource) = 0;
};

} // namespace aengine::render
