#pragma once

#include "aengine/render/canvas_item.h"

namespace aengine::asset {
class AssetScope;
}

namespace aengine::effect {

class ScreenEffect : public render::CanvasItem {
public:
  virtual ~ScreenEffect() = default;

  virtual bool open(asset::AssetScope &assets) {
    (void)assets;
    return true;
  }

  virtual void update(double dt) = 0;

protected:
  ScreenEffect() = default;
};

} // namespace aengine::effect
