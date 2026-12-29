#pragma once

namespace aengine::render {

class AntiAliasingRegistry;

// 注册引擎内置的抗锯齿方法。由 FrameRenderer 初始化时调用。
void registerBuiltinAntiAliasingMethods(AntiAliasingRegistry &registry);

} // namespace aengine::render
