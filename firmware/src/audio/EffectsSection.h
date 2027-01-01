#pragma once

#include <Audio.h>

namespace klavikist {

/// Feedback delay and reverb in parallel with the dry signal.
class EffectsSection {
 public:
  EffectsSection();

  void setDelayMix(float level) { output_.gain(DELAY, level); }
  void setDelayTime(float milliseconds) { delay_.delay(0, milliseconds); }
  void setDelayFeedback(float level) { delayInput_.gain(FEEDBACK, level); }
  void setReverbMix(float level) { output_.gain(REVERB, level); }
  void setReverbSize(float size) { reverb_.roomsize(size); }

  /// The dry signal must be connected from here, as it feeds three inputs.
  void connectInput(AudioStream &source);
  AudioStream &output() { return output_; }

 private:
  enum DelayInput { SIGNAL, FEEDBACK };
  enum OutputInput { DRY, DELAY, REVERB };

  AudioMixer4 delayInput_;
  AudioEffectDelay delay_;
  AudioEffectFreeverb reverb_;
  AudioMixer4 output_;

  AudioConnection sourceToOutput_;
  AudioConnection sourceToDelay_;
  AudioConnection sourceToReverb_;
  AudioConnection inputToDelay_{delayInput_, 0, delay_, 0};
  AudioConnection delayToInput_{delay_, 0, delayInput_, FEEDBACK};
  AudioConnection delayToOutput_{delay_, 0, output_, DELAY};
  AudioConnection reverbToOutput_{reverb_, 0, output_, REVERB};
};

}  // namespace klavikist
