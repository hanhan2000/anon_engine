#pragma once

#include "aengine/math/vec.h"
#include "aengine/render/blend_mode.h"
#include "aengine/render/canvas_item.h"
#include "aengine/render/color.h"
#include "aengine/render/render_resource_id.h"

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace aengine::render {

struct CanvasVertex {
  math::Vec2 position;
  float u = 0.0f;
  float v = 0.0f;
  Color color{Color::WHITE};
};

struct CanvasDrawCommand {
  TextureResourceId texture;

  std::uint32_t vertexOffset = 0;
  std::uint32_t vertexCount = 0;
  std::uint32_t indexOffset = 0;
  std::uint32_t indexCount = 0;

  BlendMode blend = BlendMode::Alpha;
  int layer = 0;
  int depth = 0;
  bool silhouette = false;
  bool snapToRenderTarget = false;

  bool topLevel = false;
  bool clipEnabled = false;
  ClipRect clip;

  // 为空时使用引擎内置的 canvas 顶点 shader。
  std::string materialVertexPath;
  std::string materialFragmentPath;
  std::array<float, 4> materialParams{};
};

struct CanvasDisplayList {
  std::vector<CanvasVertex> vertices;
  std::vector<std::uint32_t> indices;
  std::vector<CanvasDrawCommand> commands;

  bool empty() const { return this->commands.empty(); }
};

} // namespace aengine::render
