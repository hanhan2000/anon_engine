#include "aengine/render/canvas_item.h"

#include "aengine/render/canvas_space.h"

namespace aengine::render {

CanvasItem::~CanvasItem() { this->detach(); }

void CanvasItem::attach(CanvasSpace &space) {
  if (this->space == &space)
    return;

  this->detach();
  this->space = &space;
  space.add(this);
}

void CanvasItem::detach() {
  if (this->space == nullptr)
    return;

  this->space->remove(this);
  this->space = nullptr;
}

} // namespace aengine::render
