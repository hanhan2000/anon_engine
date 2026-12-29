#pragma once

#include <string_view>

namespace aengine::render {

enum class BuiltinShader {
  FullscreenVertex,
  CanvasVertex,
  ComponentVertex,
  ComponentFragment,
  ComponentSilhouetteFragment,
  CompositeVertex,
  CompositeFragment,
  ShadowVertex,
  ShadowFragment,
  BlurFragment,
  DistortFragment,
  LayerCompositeFragment,
  CopyFragment,
  FxaaFragment,
};

// 内置 shader 的源码在构建时嵌入库，运行时不需要资产目录中的 shader 文件。
std::string_view builtinShaderSource(BuiltinShader shader);

} // namespace aengine::render
