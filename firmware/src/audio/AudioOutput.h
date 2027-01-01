#pragma once

#include <Audio.h>

namespace klavikist {

/// The Audio Shield: sends one mono signal to both sides of the headphones.
class AudioOutput {
 public:
  /// Returns false when the codec does not answer.
  bool begin();
  void connectInput(AudioStream &source);

 private:
  AudioOutputI2S i2s_;
  AudioControlSGTL5000 codec_;
  AudioConnection left_;
  AudioConnection right_;
};

}  // namespace klavikist
