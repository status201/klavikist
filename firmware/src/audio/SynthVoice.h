#pragma once

#include <Audio.h>
#include <Parameter.h>

namespace klavikist {

/// One voice: main and sub oscillator -> mixer -> low-pass filter -> envelope.
class SynthVoice {
 public:
  SynthVoice();

  void start(float frequency, float level);
  void stop() { envelope_.noteOff(); }

  void setFrequency(float frequency);
  void setWaveform(Waveform waveform);
  void setSubLevel(float level) { mixer_.gain(SUB_INPUT, level); }

  AudioFilterStateVariable &filter() { return filter_; }
  AudioEffectEnvelope &envelope() { return envelope_; }
  AudioStream &output() { return envelope_; }

 private:
  static constexpr int MAIN_INPUT = 0;
  static constexpr int SUB_INPUT = 1;

  AudioSynthWaveform mainOscillator_;
  AudioSynthWaveform subOscillator_;
  AudioMixer4 mixer_;
  AudioFilterStateVariable filter_;
  AudioEffectEnvelope envelope_;

  AudioConnection mainToMixer_{mainOscillator_, 0, mixer_, MAIN_INPUT};
  AudioConnection subToMixer_{subOscillator_, 0, mixer_, SUB_INPUT};
  AudioConnection mixerToFilter_{mixer_, 0, filter_, 0};
  AudioConnection lowPassToEnvelope_{filter_, 0, envelope_, 0};

  Waveform waveform_ = Waveform::Sawtooth;
};

}  // namespace klavikist
