// A car's engine out of a mod's own recordings: loops of one engine speed each, blended by engine speed, by how hard the
// engine pulls and by gear. No game and no files here: mod/engine_sound.cpp feeds it.
#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace gt::sound {

inline constexpr float kEngineRate = 44100.0f;

// One channel, at its own rate.
struct Recording {
  std::vector<std::int16_t> pcm;
  int rate = 44100;
};
using RecordingPtr = std::shared_ptr<const Recording>;

// Makes the end of a loop run into its beginning when it would click there. A clean loop stays as it is.
void mend_loop(std::vector<std::int16_t>& pcm, int rate);

struct EngineLoopSound {
  float rpm = 1000.0f;
  RecordingPtr sound;
};
struct EngineSounds {
  struct Set {
    int gear = 0;  // 0: every gear without a set of its own
    std::vector<EngineLoopSound> on, off;  // by engine speed
  };
  std::vector<Set> sets;  // the first is the one of gear 0
  RecordingPtr shift, whistle, blow_off;
};

class EngineBlend {
 public:
  struct Drive {
    float rpm = 1000.0f;
    float load = 0.0f;  // 1 pulls as hard as it can, 0 rolls, -1 holds the car back
    int gear = 0;
    float whistle = 0.0f, whistle_pitch = 1.0f;  // how loud, how fast
  };

  explicit EngineBlend(std::shared_ptr<const EngineSounds> sounds);
  // What the car does now; its sound glides there.
  void drive(const Drive& now);
  void blow_off(float level);
  // Writes the next `frames` samples; `pitch` is what movement towards the listener does to them, 1: nothing.
  void render(std::int16_t* out, std::size_t frames, float pitch);

 private:
  struct Track {
    const EngineLoopSound* loop;
    double at = 0.0;
    float gain = 0.0f, wanted = 0.0f;
  };
  struct Shot {
    const Recording* sound = nullptr;
    double at = 0.0;
    float level = 0.0f;
  };
  void aim(std::size_t set, float weight, float on);
  void block(float* out, std::size_t frames, float pitch);

  std::shared_ptr<const EngineSounds> sounds_;
  std::vector<Track> tracks_;  // of all sets, on before off
  std::vector<std::size_t> first_;  // of each set in tracks_
  Drive now_;
  bool started_ = false;
  float rpm_ = 0.0f, on_ = 0.0f;
  std::size_t set_ = 0, before_ = 0;
  float changed_ = 1.0f;  // from before_ to set_
  double whistle_at_ = 0.0;
  float whistle_ = 0.0f, whistle_pitch_ = 1.0f;
  Shot shift_, blow_off_;
};

}  // namespace gt::sound
