#include "EffectsSection.h"

namespace klavikist {

namespace {
constexpr float DRY_LEVEL = 0.9f;
constexpr float DELAY_SEND_LEVEL = 0.8f;
constexpr float REVERB_DAMPING = 0.5f;
}  // namespace

EffectsSection::EffectsSection() {
  output_.gain(DRY, DRY_LEVEL);
  delayInput_.gain(SIGNAL, DELAY_SEND_LEVEL);
  reverb_.damping(REVERB_DAMPING);
}

void EffectsSection::connectInput(AudioStream &source) {
  sourceToOutput_.connect(source, 0, output_, DRY);
  sourceToDelay_.connect(source, 0, delayInput_, SIGNAL);
  sourceToReverb_.connect(source, 0, reverb_, 0);
}

}  // namespace klavikist
