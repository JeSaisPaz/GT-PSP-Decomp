// Mods' own sounds: WAV and Ogg Vorbis decoded with FFmpeg and added to the game's sound, 44.1 kHz stereo.
// Everything runs on the thread the game's sound is output on (its guest threads are fibers of one).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace gt::sound {

inline constexpr int kVoices = 16;
inline constexpr std::uint32_t kRate = 44100u;
inline constexpr std::size_t kMaxFileBytes = 16u << 20;  // as rust/gtcore checks a package
inline constexpr int kMaxSoundSeconds = 60;              // a sound is decoded whole; longer ones are music

using File = std::shared_ptr<const std::vector<std::uint8_t>>;

// Decodes a file held in memory to stereo s16 at its own rate.
class Stream {
 public:
  // nullptr with `why` when it is not a mono or stereo WAV or Ogg Vorbis of 8 to 96 kHz.
  static std::unique_ptr<Stream> open(File file, std::string* why = nullptr);
  ~Stream();
  Stream(const Stream&) = delete;
  Stream& operator=(const Stream&) = delete;

  int rate() const;
  // Appends the next decoded frames (two samples each); false at the end.
  bool read(std::vector<std::int16_t>& out);
  bool rewind();

 private:
  struct State;
  explicit Stream(std::unique_ptr<State> state);
  std::unique_ptr<State> s_;
};

struct Clip {
  std::vector<std::int16_t> pcm;
  int rate = 0;
};

// The whole of a sound; nullptr with `why` (as Stream::open, or longer than kMaxSoundSeconds).
std::shared_ptr<const Clip> decode(File file, std::string* why = nullptr);

class Mixer {
 public:
  // A sound at `volume` (0..1); the longest playing sound gives way when all voices are taken. Returns its id (> 0).
  int play(std::shared_ptr<const Clip> clip, float volume, int owner);
  // The one piece of music; the one playing fades out as this one fades in over `fade_ms`.
  int music(std::unique_ptr<Stream> stream, bool loop, int fade_ms, float volume, int owner);
  bool stop(int id);
  void stop_music(int fade_ms);
  void stop_owner(int owner);  // a mod that is switched off
  void stop_all();
  // The player's volume settings for where the game is now, 0..1.
  void set_gains(float sounds, float music);
  bool music_playing() const;  // false once it has ended or was told to stop
  int music_owner() const;     // -1: none
  int voices() const { return busy_; }
  // Adds the voices to `frames` frames of the game's sound.
  void mix(std::int16_t* out, std::size_t frames);

 private:
  struct Voice {
    int id = 0;  // 0: free
    int owner = -1;
    bool is_music = false, loop = false, stopping = false;
    float volume = 1.0f, fade = 1.0f, fade_step = 0.0f;
    std::shared_ptr<const Clip> clip;
    std::unique_ptr<Stream> stream;
    std::vector<std::int16_t> window;  // what the stream has decoded and not yet played
    double pos = 0.0, step = 1.0;      // source frames
  };
  Voice& take();
  void free(Voice& v);
  static void fade_out(Voice& v, int fade_ms);

  std::array<Voice, kVoices> voices_;
  float sound_gain_ = 1.0f, music_gain_ = 1.0f;
  int next_id_ = 0, busy_ = 0;
};

}  // namespace gt::sound
