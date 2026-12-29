#pragma once

#include "aengine/audio/audio_decoder.h"

namespace aengine::audio {

class MiniaudioDecoder : public AudioDecoder {
public:
  bool decode(const AudioSource &source, AudioBuffer &buffer) override;
};

} // namespace aengine::audio
