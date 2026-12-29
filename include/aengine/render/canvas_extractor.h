#pragma once

#include "aengine/render/canvas_display_list.h"
#include "aengine/render/canvas_space.h"
#include "aengine/render/render_view.h"

namespace aengine::render {

void extractCanvasSpace(const CanvasSpace &space, const View2D &view,
                        bool pixelSnap, CanvasDisplayList &out);

} // namespace aengine::render
