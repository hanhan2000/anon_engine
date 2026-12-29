#include "aengine/render/lighting.h"

#include "aengine/render/render_world.h"

namespace aengine::render {

DirectionalLight::~DirectionalLight() { this->detach(); }

void DirectionalLight::attach(RenderWorld &space) {
  if (this->space == &space)
    return;

  this->detach();
  this->space = &space;
  space.addLight(this);
}

void DirectionalLight::detach() {
  if (this->space == nullptr)
    return;

  this->space->removeLight(this);
  this->space = nullptr;
}

} // namespace aengine::render
