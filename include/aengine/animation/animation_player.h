#pragma once

#include "aengine/animation/animation.h"

namespace aengine::animation {

class AnimationPlayer {
private:
  Animation *animation = nullptr;

  float speed = 1.0f;
  float elapsed = 0.0f;

public:
  void play(Animation *animation, float speed = 1.0f);

  void update(float dt);

  float getSpeed() const;
  void setSpeed(float speed);

  const Frame *getCurrentFrame() const;

  int getCurrentFrameIndex() const;
  bool isFinished() const;

  float getElapsed() const;
};

} // namespace aengine::animation
