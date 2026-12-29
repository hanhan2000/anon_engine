#pragma once

#include "aengine/animation/animation_parameter.h"
#include "aengine/animation/animation_player.h"
#include "aengine/animation/animation_state.h"

#include <string>
#include <unordered_map>
#include <vector>

namespace aengine::animation {

class AnimationStateMachine {
private:
  std::unordered_map<std::string, AnimationState> states;
  std::vector<AnimationTransition> transitions;

  AnimationParameters parameters;
  AnimationPlayer player;

  std::string currentState;

  bool matches(const AnimationTransition &transition) const;

public:
  void addState(AnimationState state);

  void addTransition(AnimationTransition transition);

  void setInitialState(const std::string &name);
  void playState(const std::string &name);

  void setBool(const std::string &name, bool value);
  void setFloat(const std::string &name, float value);
  void setTrigger(const std::string &name);

  void update(float dt);

  const Frame *getCurrentFrame() const;
  const std::string &getCurrentState() const;
};

} // namespace aengine::animation
