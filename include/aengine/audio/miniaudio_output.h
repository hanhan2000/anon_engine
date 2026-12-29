#pragma once

#include "aengine/audio/audio_output.h"

#include <memory>

namespace aengine::audio {

class MiniaudioOutput : public AudioOutput {
private:
  struct Impl;

  std::unique_ptr<Impl> impl;

public:
  MiniaudioOutput();
  ~MiniaudioOutput() override;

  MiniaudioOutput(const MiniaudioOutput &) = delete;
  MiniaudioOutput &operator=(const MiniaudioOutput &) = delete;

  bool initialize(const AudioOutputConfig &config,
                  AudioRenderCallback callback, void *user) override;

  void shutdown() override;
};

} // namespace aengine::audio
