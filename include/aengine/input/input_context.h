#pragma once

#include "aengine/input/mapping.h"

namespace aengine::input {

class InputContext {
private:
  InputMapping mapping;

public:
  InputContext() = default;
  ~InputContext() = default;

  InputContext(const InputContext &) = delete;
  InputContext &operator=(const InputContext &) = delete;

  InputMapping &getMapping() { return this->mapping; }

  void releaseAll() { this->mapping.releaseAll(); }
};

} // namespace aengine::input
