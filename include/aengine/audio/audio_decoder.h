#pragma once

#include "aengine/audio/audio_buffer.h"

namespace aengine::audio {

class AudioSource;

class AudioDecoder {
public:
  virtual ~AudioDecoder() = default;

  virtual bool decode(const AudioSource &source, AudioBuffer &buffer) = 0;
};

} // namespace aengine::audio
