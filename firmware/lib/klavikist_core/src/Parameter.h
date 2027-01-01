#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace klavikist {

/// Every sound parameter, in the order of the KeyStep banks (four per bank).
enum class ParameterId : uint8_t {
  ReverbMix, DelayMix, DelayTime, DelayFeedback,
  Cutoff, Resonance, VibratoRate, VibratoDepth,
  Attack, Decay, Sustain, Release,
  Waveform, ReverbSize, SubLevel, Volume,
  Count
};

constexpr size_t PARAMETER_COUNT = static_cast<size_t>(ParameterId::Count);
constexpr size_t PARAMETERS_PER_BANK = 4;
constexpr size_t BANK_COUNT = PARAMETER_COUNT / PARAMETERS_PER_BANK;
constexpr uint8_t MIDI_VALUE_MAX = 127;

constexpr size_t indexOf(ParameterId id) { return static_cast<size_t>(id); }
constexpr size_t bankOf(ParameterId id) { return indexOf(id) / PARAMETERS_PER_BANK; }
constexpr ParameterId parameterAt(size_t bank, size_t column) {
  return static_cast<ParameterId>(bank * PARAMETERS_PER_BANK + column);
}

enum class Waveform : uint8_t { Sawtooth, Square, Triangle, Sine, Count };

/// How a knob position maps to the range of a parameter.
enum class Curve : uint8_t { Linear, Squared, Exponential, Stepped };

/// How a parameter value is shown to the player.
enum class Unit : uint8_t { Percent, Milliseconds, Hertz, WaveformName };

struct ParameterSpec {
  ParameterId id;
  uint8_t controlChange;
  const char *name;
  const char *shortName;  // five characters at most, to fit a display column
  uint8_t defaultPosition;
  float minimum;
  float maximum;
  Curve curve;
  Unit unit;
};

const ParameterSpec &specOf(ParameterId id);
const char *bankName(size_t bank);
const char *waveformName(Waveform waveform);

/// Finds the parameter for a MIDI control change, or nullptr if there is none.
const ParameterSpec *findByControlChange(uint8_t controlChange);

/// The knob positions (0..127) of one sound, and the only place that converts them.
class ParameterSet {
 public:
  ParameterSet();

  void setPosition(ParameterId id, uint8_t position);
  uint8_t position(ParameterId id) const { return positions_[indexOf(id)]; }

  /// Position converted to the unit the audio engine works with.
  float value(ParameterId id) const;
  Waveform waveform() const;

  /// Writes the value as the player reads it, such as "1.9 kHz" or "35 %".
  void format(ParameterId id, char *out, size_t size) const;

 private:
  std::array<uint8_t, PARAMETER_COUNT> positions_;
};

}  // namespace klavikist
