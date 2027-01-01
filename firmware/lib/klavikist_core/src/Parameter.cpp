#include "Parameter.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace klavikist {

namespace {

// The single source of truth for control numbers, names, defaults and ranges.
// Control numbers are the KeyStep factory settings, see ADR-003.
constexpr ParameterSpec SPECS[PARAMETER_COUNT] = {
    // Bank A
    {ParameterId::ReverbMix, 16, "Reverb mix", "REV", 19, 0.0f, 1.0f, Curve::Linear, Unit::Percent},
    {ParameterId::DelayMix, 17, "Delay mix", "DELAY", 0, 0.0f, 1.0f, Curve::Linear, Unit::Percent},
    {ParameterId::DelayTime, 18, "Delay time", "TIME", 61, 20.0f, 600.0f, Curve::Linear, Unit::Milliseconds},
    {ParameterId::DelayFeedback, 19, "Delay feedback", "FEEDB", 52, 0.0f, 0.85f, Curve::Linear, Unit::Percent},
    // Bank B
    {ParameterId::Cutoff, 74, "Cutoff", "CUT", 83, 60.0f, 12000.0f, Curve::Exponential, Unit::Hertz},
    {ParameterId::Resonance, 71, "Resonance", "RESO", 10, 0.7f, 4.5f, Curve::Linear, Unit::Percent},
    {ParameterId::VibratoRate, 76, "Vibrato rate", "RATE", 62, 0.3f, 10.0f, Curve::Linear, Unit::Hertz},
    {ParameterId::VibratoDepth, 77, "Vibrato depth", "DEPTH", 0, 0.0f, 1.0f, Curve::Linear, Unit::Percent},
    // Bank C
    {ParameterId::Attack, 73, "Attack", "ATT", 5, 1.0f, 3000.0f, Curve::Squared, Unit::Milliseconds},
    {ParameterId::Decay, 75, "Decay", "DEC", 40, 1.0f, 3000.0f, Curve::Squared, Unit::Milliseconds},
    {ParameterId::Sustain, 97, "Sustain", "SUS", 89, 0.0f, 1.0f, Curve::Linear, Unit::Percent},
    {ParameterId::Release, 72, "Release", "REL", 31, 1.0f, 5000.0f, Curve::Squared, Unit::Milliseconds},
    // Bank D
    {ParameterId::Waveform, 80, "Waveform", "WAVE", 0, 0.0f, 3.0f, Curve::Stepped, Unit::WaveformName},
    {ParameterId::ReverbSize, 81, "Reverb size", "SIZE", 76, 0.0f, 1.0f, Curve::Linear, Unit::Percent},
    {ParameterId::SubLevel, 82, "Sub oscillator", "SUB", 0, 0.0f, 0.7f, Curve::Linear, Unit::Percent},
    {ParameterId::Volume, 83, "Volume", "VOL", 102, 0.0f, 1.0f, Curve::Linear, Unit::Percent},
};

const char *const BANK_NAMES[BANK_COUNT] = {"EFFECTS", "FILTER", "ENVELOPE", "SOUND"};
const char *const WAVEFORM_NAMES[] = {"sawtooth", "square", "triangle", "sine"};

float convert(const ParameterSpec &spec, float amount) {
  const float range = spec.maximum - spec.minimum;
  switch (spec.curve) {
    case Curve::Squared:
      return spec.minimum + amount * amount * range;
    case Curve::Exponential:
      return spec.minimum * std::pow(spec.maximum / spec.minimum, amount);
    case Curve::Stepped:
      return spec.minimum + std::min(std::floor(amount * (range + 1.0f)), range);
    case Curve::Linear:
      break;
  }
  return spec.minimum + amount * range;
}

/// Prints a value with one or two decimals without needing float support in printf.
void formatDecimal(float value, int decimals, const char *unit, char *out, size_t size) {
  const int scale = decimals == 2 ? 100 : 10;
  const int scaled = static_cast<int>(std::lround(value * scale));
  std::snprintf(out, size, "%d.%0*d %s", scaled / scale, decimals, scaled % scale, unit);
}

void formatHertz(float hertz, char *out, size_t size) {
  if (hertz >= 1000.0f) {
    formatDecimal(hertz / 1000.0f, 1, "kHz", out, size);
  } else if (hertz < 20.0f) {
    formatDecimal(hertz, 1, "Hz", out, size);
  } else {
    std::snprintf(out, size, "%d Hz", static_cast<int>(std::lround(hertz)));
  }
}

void formatMilliseconds(float milliseconds, char *out, size_t size) {
  const int rounded = static_cast<int>(std::lround(milliseconds));
  if (rounded >= 1000) {
    formatDecimal(milliseconds / 1000.0f, 2, "s", out, size);
  } else {
    std::snprintf(out, size, "%d ms", rounded);
  }
}

}  // namespace

const ParameterSpec &specOf(ParameterId id) { return SPECS[indexOf(id)]; }
const char *bankName(size_t bank) { return BANK_NAMES[bank]; }
const char *waveformName(Waveform waveform) { return WAVEFORM_NAMES[static_cast<size_t>(waveform)]; }

const ParameterSpec *findByControlChange(uint8_t controlChange) {
  const auto *match = std::find_if(std::begin(SPECS), std::end(SPECS), [controlChange](const ParameterSpec &spec) {
    return spec.controlChange == controlChange;
  });
  return match == std::end(SPECS) ? nullptr : match;
}

ParameterSet::ParameterSet() {
  for (const ParameterSpec &spec : SPECS) positions_[indexOf(spec.id)] = spec.defaultPosition;
}

void ParameterSet::setPosition(ParameterId id, uint8_t position) {
  positions_[indexOf(id)] = std::min(position, MIDI_VALUE_MAX);
}

float ParameterSet::value(ParameterId id) const {
  return convert(specOf(id), static_cast<float>(position(id)) / MIDI_VALUE_MAX);
}

Waveform ParameterSet::waveform() const {
  return static_cast<Waveform>(static_cast<uint8_t>(value(ParameterId::Waveform)));
}

void ParameterSet::format(ParameterId id, char *out, size_t size) const {
  switch (specOf(id).unit) {
    case Unit::Percent:
      std::snprintf(out, size, "%d %%", (position(id) * 100 + MIDI_VALUE_MAX / 2) / MIDI_VALUE_MAX);
      break;
    case Unit::Milliseconds:
      formatMilliseconds(value(id), out, size);
      break;
    case Unit::Hertz:
      formatHertz(value(id), out, size);
      break;
    case Unit::WaveformName:
      std::snprintf(out, size, "%s", waveformName(waveform()));
      break;
  }
}

}  // namespace klavikist
