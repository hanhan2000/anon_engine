#pragma once

#include "aengine/script/task_runner.h"

namespace aengine::scene {
class Scene;
}

namespace aengine::entity {

class Entity {
private:
  friend class scene::Scene;

  script::TaskScope tasks;

protected:
  scene::Scene *scene = nullptr;

  virtual void bind(scene::Scene &scene) = 0;

public:
  virtual ~Entity() = default;

  Entity() = default;
  Entity(const Entity &) = delete;
  Entity &operator=(const Entity &) = delete;

  virtual void onAttach() {}

  virtual void onDetach() {}

  scene::Scene *getScene() const { return this->scene; }

  script::TaskHandle startTask(script::Task task);

  void cancelTasks();
};

} // namespace aengine::entity
