#pragma once

#include "aengine/render/anti_aliasing.h"
#include "aengine/render/render_graph.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>

namespace aengine::rhi {
class RenderDevice;
}

namespace aengine::render {

// 方法的固定接入阶段。管线顺序由 ViewRenderer 决定，方法只实现自己的阶段。
enum class AntiAliasingStage {
  // 3D 场景 HDR 颜色 resolved 之后、glow/composite 之前。
  SceneHdr,
  // 层合成、效果和 view feature 之后的组最终 LDR 画面。
  FinalImage,
};

struct AntiAliasingRequirements {
  bool depth = false;
  bool motionVectors = false;
  bool history = false;
};

struct AntiAliasingContextInfo {
  bool hasDepth = false;
  bool hasMotionVectors = false;
  bool hasHistory = false;
};

struct AntiAliasingMethodDesc {
  AntiAliasingStage stage = AntiAliasingStage::FinalImage;
  AntiAliasingRequirements requirements;
  // 方法自己处理时间采样时，禁止把 MSAA 用于其输入场景。
  bool disableMsaa = false;
};

struct AntiAliasingMethodInit {
  rhi::RenderDevice &device;
  const std::string &assetRoot;
};

struct AntiAliasingApplyContext {
  RenderGraph &graph;
  int width = 0;
  int height = 0;
  bool linearOutput = true;
  AntiAliasingQuality quality = AntiAliasingQuality::High;
  RenderGraph::TextureHandle color;
  // 方法实例在管线内共享；需要持久化的状态可按这些标识和帧信息区分。
  std::size_t viewIndex = 0;
  std::size_t groupIndex = 0;
  std::size_t layerIndex = 0;
  std::uint32_t frameSlot = 0;
  std::uint64_t frameSerial = 0;
};

// 可注册的屏幕空间抗锯齿方法。方法实例由管线持有，apply 可以为当前阶段
// 添加一个或多个 RenderGraph pass。
class AntiAliasingMethod {
public:
  virtual ~AntiAliasingMethod() = default;

  // 创建 GPU 资源；失败时管线会回退并记录一次警告。
  virtual bool create(AntiAliasingMethodInit &init) = 0;
  // 释放 create 中创建的资源。
  virtual void destroy() = 0;

  // 在当前阶段添加 pass，返回新的颜色目标；没有添加 pass 时返回原目标。
  virtual RenderGraph::TextureHandle
  apply(AntiAliasingApplyContext &context) = 0;
};

using AntiAliasingMethodFactory =
    std::function<std::unique_ptr<AntiAliasingMethod>()>;

} // namespace aengine::render
