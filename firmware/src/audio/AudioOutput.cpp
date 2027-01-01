#include "AudioOutput.h"

#include "../BoardConfig.h"
#include "../I2cBus.h"

namespace klavikist {

namespace {
constexpr float HEADPHONE_VOLUME = 0.45f;  // 0.8 is the maximum without distortion
}

bool AudioOutput::begin() {
  if (!codec_.enable() || !isI2cDevicePresent(board::CODEC_ADDRESS)) return false;
  return codec_.volume(HEADPHONE_VOLUME);
}

void AudioOutput::connectInput(AudioStream &source) {
  left_.connect(source, 0, i2s_, 0);
  right_.connect(source, 0, i2s_, 1);
}

}  // namespace klavikist
