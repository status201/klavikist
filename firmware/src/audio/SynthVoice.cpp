#include "SynthVoice.h"

namespace klavikist {

namespace {
constexpr float MAIN_LEVEL = 0.7f;
constexpr float SUB_FREQUENCY_RATIO = 0.5f;  // one octave below the main oscillator

short toAudioWaveform(Waveform waveform) {
  switch (waveform) {
    case Waveform::Square: return WAVEFORM_BANDLIMIT_SQUARE;
    case Waveform::Triangle: return WAVEFORM_TRIANGLE;
    case Waveform::Sine: return WAVEFORM_SINE;
    default: return WAVEFORM_BANDLIMIT_SAWTOOTH;
  }
}
}  // namespace

SynthVoice::SynthVoice() {
  mainOscillator_.begin(toAudioWaveform(waveform_));
  subOscillator_.begin(WAVEFORM_BANDLIMIT_SQUARE);
  mixer_.gain(MAIN_INPUT, MAIN_LEVEL);
  setSubLevel(0.0f);
  envelope_.delay(0);
  envelope_.hold(0);
}

void SynthVoice::start(float frequency, float level) {
  setFrequency(frequency);
  mainOscillator_.amplitude(level);
  subOscillator_.amplitude(level);
  envelope_.noteOn();
}

void SynthVoice::setFrequency(float frequency) {
  mainOscillator_.frequency(frequency);
  subOscillator_.frequency(frequency * SUB_FREQUENCY_RATIO);
}

void SynthVoice::setWaveform(Waveform waveform) {
  if (waveform == waveform_) return;  // restarting an oscillator is audible
  waveform_ = waveform;
  mainOscillator_.begin(toAudioWaveform(waveform));
}

}  // namespace klavikist
