#pragma once

#include "aengine/render/builtin_shader.h"
#include "aengine/render/shader_layout.h"
#include "aengine/rhi/reflection.h"
#include "aengine/rhi/types.h"

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace aengine::rhi {
class RenderDevice;
struct RenderDeviceCaps;
}

namespace aengine::render {

class Shader {
private:
  rhi::RenderDevice *device = nullptr;
  rhi::ShaderHandle handle;
  rhi::PipelineLayoutHandle pipelineLayout;
  std::vector<rhi::DescriptorSetLayoutHandle> setLayouts;
  std::shared_ptr<const rhi::ShaderReflection> reflection;
  std::unordered_map<std::string, std::pair<std::uint32_t, std::uint32_t>>
      bindings;

  static bool readFile(const std::string &path, std::string &out);
  static bool buildAutoLayout(const rhi::ShaderReflection &reflection,
                              const rhi::RenderDeviceCaps &caps,
                              ShaderLayout &out);
  bool createFromSources(rhi::RenderDevice &device,
                         std::string_view vertexSource,
                         std::string_view fragmentSource,
                         const ShaderLayout *layout);

public:
  Shader() = default;
  ~Shader() { this->destroy(); }

  Shader(const Shader &) = delete;
  Shader &operator=(const Shader &) = delete;

  bool load(rhi::RenderDevice &device, const std::string &vertexPath,
            const std::string &fragmentPath, const ShaderLayout &layout);
  bool load(rhi::RenderDevice &device, BuiltinShader vertex,
            BuiltinShader fragment, const ShaderLayout &layout);
  bool load(rhi::RenderDevice &device, BuiltinShader vertex,
            const std::string &fragmentPath, const ShaderLayout &layout);
  bool loadFullscreen(rhi::RenderDevice &device,
                      const std::string &fragmentPath,
                      const ShaderLayout &layout);
  bool loadFullscreen(rhi::RenderDevice &device, BuiltinShader fragment,
                      const ShaderLayout &layout);
  bool loadAuto(rhi::RenderDevice &device, const std::string &vertexPath,
                const std::string &fragmentPath);
  bool loadAuto(rhi::RenderDevice &device, BuiltinShader vertex,
                BuiltinShader fragment);
  bool loadFullscreenAuto(rhi::RenderDevice &device,
                          const std::string &fragmentPath);
  bool loadFullscreenAuto(rhi::RenderDevice &device, BuiltinShader fragment);

  void destroy();

  rhi::ShaderHandle getHandle() const { return this->handle; }
  rhi::PipelineLayoutHandle getLayout() const { return this->pipelineLayout; }
  std::shared_ptr<const rhi::ShaderReflection> getReflection() const {
    return this->reflection;
  }
  rhi::DescriptorSetLayoutHandle
  getDescriptorSetLayout(std::uint32_t set) const;
  bool findBinding(const std::string &name, std::uint32_t &set,
                   std::uint32_t &binding) const;
  bool hasBinding(const std::string &name) const;
};

} // namespace aengine::render
