#include "aengine/entity/entity.h"

#include "aengine/scene/scene.h"

#include <utility>

namespace aengine::entity {

script::TaskHandle Entity::startTask(script::Task task) {
  if (this->scene == nullptr) {
    task.cancel();
    return {};
  }

  return this->tasks.start(this->scene->getTaskRunner(), std::move(task));
}

void Entity::cancelTasks() { this->tasks.cancelAll(); }

} // namespace aengine::entity
