#pragma once

#include "aengine/math/vec.h"
#include "aengine/render/color.h"

namespace aengine::render {

struct Vertex2D {
  math::Vec2 position;
  Color color;
};

} // namespace aengine::render
