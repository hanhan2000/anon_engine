#pragma once

#include "aengine/rhi/types.h"

namespace aengine::rhi {
class RenderDevice;
}

namespace aengine::render {

enum class RenderTargetFormat {
  RGBA8,
  RGBA16F,
  Depth24,
};

struct RenderTargetConfig {
  int width = 0;
  int height = 0;
  RenderTargetFormat format = RenderTargetFormat::RGBA8;
  bool color = true;
  bool depth = false;
  bool depthSampled = false;
  bool linear = false;
  std::uint32_t samples = 1;

  bool operator==(const RenderTargetConfig &) const = default;
};

struct RenderTargetRef {
  rhi::RenderTargetHandle handle;
  rhi::TextureHandle colorTexture;
  rhi::TextureHandle depthTexture;
  rhi::SamplerHandle sampler;
  int width = 0;
  int height = 0;
  std::uint32_t sampleCount = 1;
};

class RenderTarget {
private:
  rhi::RenderDevice *device = nullptr;
  rhi::RenderTargetHandle handle;
  rhi::TextureHandle colorTexture;
  rhi::TextureHandle depthTexture;
  rhi::SamplerHandle sampler;

  int width = 0;
  int height = 0;
  std::uint32_t sampleCount = 1;

public:
  RenderTarget() = default;
  ~RenderTarget() { this->destroy(); }

  RenderTarget(const RenderTarget &) = delete;
  RenderTarget &operator=(const RenderTarget &) = delete;

  bool create(rhi::RenderDevice &device, const RenderTargetConfig &config);
  void destroy();

  rhi::RenderTargetHandle getHandle() const { return this->handle; }
  rhi::TextureHandle getColorTextureHandle() const {
    return this->colorTexture;
  }
  rhi::TextureHandle getDepthTextureHandle() const {
    return this->depthTexture;
  }
  rhi::SamplerHandle getSampler() const { return this->sampler; }

  int getWidth() const { return this->width; }
  int getHeight() const { return this->height; }
  std::uint32_t getSampleCount() const { return this->sampleCount; }

  RenderTargetRef getRef() const {
    return RenderTargetRef{
        .handle = this->handle,
        .colorTexture = this->colorTexture,
        .depthTexture = this->depthTexture,
        .sampler = this->sampler,
        .width = this->width,
        .height = this->height,
        .sampleCount = this->sampleCount,
    };
  }
};

RenderTargetRef getRenderTargetRef(rhi::RenderDevice &device,
                                   rhi::RenderTargetHandle handle);

} // namespace aengine::render
