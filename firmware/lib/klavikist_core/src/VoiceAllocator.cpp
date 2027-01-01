#include "VoiceAllocator.h"

#include <algorithm>

namespace klavikist {

namespace {
bool plays(const VoiceAllocator::Voice &voice, uint8_t channel, uint8_t note) {
  return voice.note == note && voice.channel == channel;
}
}  // namespace

size_t VoiceAllocator::press(uint8_t channel, uint8_t note) {
  const size_t index = chooseVoice(channel, note);
  voices_[index] = {note, channel, true, true, nextOrder_++};
  return index;
}

VoiceMask VoiceAllocator::release(uint8_t channel, uint8_t note) {
  for (Voice &voice : voices_) {
    if (plays(voice, channel, note)) voice.keyDown = false;
  }
  return sustain_ ? VoiceMask{} : silenceReleasedKeys();
}

VoiceMask VoiceAllocator::setSustain(bool down) {
  sustain_ = down;
  return sustain_ ? VoiceMask{} : silenceReleasedKeys();
}

VoiceMask VoiceAllocator::releaseAll() {
  for (Voice &voice : voices_) voice.keyDown = false;
  return silenceReleasedKeys();
}

VoiceAllocator::HeldVoices VoiceAllocator::heldVoices() const {
  HeldVoices held;
  for (size_t i = 0; i < VOICE_COUNT; i++) {
    if (voices_[i].keyDown) held.indices[held.count++] = i;
  }
  std::sort(held.indices.begin(), held.indices.begin() + held.count,
            [this](size_t a, size_t b) { return voices_[a].startOrder < voices_[b].startOrder; });
  return held;
}

size_t VoiceAllocator::chooseVoice(uint8_t channel, uint8_t note) const {
  // Lower rank wins; equal ranks go to the voice that started longest ago.
  const auto rank = [channel, note](const Voice &voice) {
    if (voice.sounding && plays(voice, channel, note)) return 0;
    return voice.sounding ? 2 : 1;
  };
  const auto best = std::min_element(voices_.begin(), voices_.end(), [&rank](const Voice &a, const Voice &b) {
    return rank(a) != rank(b) ? rank(a) < rank(b) : a.startOrder < b.startOrder;
  });
  return static_cast<size_t>(best - voices_.begin());
}

VoiceMask VoiceAllocator::silenceReleasedKeys() {
  VoiceMask silenced;
  for (size_t i = 0; i < VOICE_COUNT; i++) {
    if (!voices_[i].sounding || voices_[i].keyDown) continue;
    voices_[i].sounding = false;
    silenced.set(i);
  }
  return silenced;
}

}  // namespace klavikist
