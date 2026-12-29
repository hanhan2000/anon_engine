#pragma once

#include <cstdint>
#include <string>

namespace aengine::render {

// 内置 FXAA 的注册名；自定义方法使用注册时提供的名字。
inline constexpr const char *ANTI_ALIASING_METHOD_FXAA = "fxaa";

enum class AntiAliasingQuality {
  Low,
  Medium,
  High,
  Ultra,
};

struct AntiAliasingConfig {
  // 1 = 关闭，2/4/8 = MSAA。对所有内容层（3D 与 2D）生效。
  std::uint32_t msaaSamples = 1;
  // 已注册的抗锯齿方法名；为空表示关闭。
  std::string method;
  AntiAliasingQuality quality = AntiAliasingQuality::High;

  bool operator==(const AntiAliasingConfig &) const = default;
};

} // namespace aengine::render
