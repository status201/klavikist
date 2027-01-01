#pragma once

#include <Parameter.h>
#include <PerformanceControls.h>
#include <TempoTracker.h>
#include <VoiceAllocator.h>

#include "Screen.h"

namespace klavikist {

/// Overview while playing: waveform, tempo, held notes, voices and strips.
class HomeScreen final : public Screen {
 public:
  HomeScreen(const ParameterSet &parameters, const VoiceAllocator &voices, const PerformanceControls &controls,
             const TempoTracker &tempo)
      : parameters_(parameters), voices_(voices), controls_(controls), tempo_(tempo) {}

  void draw(U8G2 &canvas) const override;

 private:
  void drawHeader(U8G2 &canvas) const;
  void drawHeldNotes(U8G2 &canvas) const;
  void drawVoices(U8G2 &canvas) const;
  void drawControls(U8G2 &canvas) const;

  const ParameterSet &parameters_;
  const VoiceAllocator &voices_;
  const PerformanceControls &controls_;
  const TempoTracker &tempo_;
};

}  // namespace klavikist
