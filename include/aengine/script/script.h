#pragma once

#include "aengine/script/task.h"

namespace aengine::script {

class Script {
public:
  virtual ~Script() = default;

  Script(const Script &) = delete;
  Script &operator=(const Script &) = delete;

  virtual Task run() = 0;
  virtual void onEnd(bool skipped) { (void)skipped; }

protected:
  Script() = default;
};

} // namespace aengine::script
