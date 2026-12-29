#pragma once

#include "aengine/rhi/device.h"

#include <vector>

namespace aengine::render {

// 帧槽级临时 descriptor set；只在该帧槽的 fence 完成后 reset。
class DescriptorSetArena {
private:
  rhi::RenderDevice *device = nullptr;
  std::vector<rhi::DescriptorSetHandle> sets;

public:
  DescriptorSetArena() = default;
  ~DescriptorSetArena() { this->reset(); }

  DescriptorSetArena(const DescriptorSetArena &) = delete;
  DescriptorSetArena &operator=(const DescriptorSetArena &) = delete;

  void initialize(rhi::RenderDevice &device);
  void reset();

  rhi::DescriptorSetHandle
  create(const rhi::DescriptorSetDesc &desc);
};

} // namespace aengine::render
