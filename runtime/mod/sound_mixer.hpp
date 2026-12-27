// Sounds of mods and the player's own music: WAV, Ogg Vorbis and FLAC decoded with FFmpeg and added to the game's sound, 44.1 kHz stereo.
// Everything runs on the thread the game's sound is output on (its guest threads are fibers of one).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace gt::sound {

inline constexpr int kVoices = 16;
inline constexpr std::uint32_t kRate = 44100u;
inline constexpr std::size_t kMaxFileBytes = 16u << 20;  // as rust/gtcore checks a package
inline constexpr int kMaxSoundSeconds = 60;              // a sound is decoded whole; longer ones are music

using File = std::shared_ptr<const std::vector<std::uint8_t>>;

// A regular file of the disk opened for reading; FIFOs and devices are refused. The player may rename or delete it
// meanwhile (on Windows too), and what was opened is still read.
class DiskFile {
 public:
  DiskFile() = default;
  DiskFile(const DiskFile&) = delete;
  DiskFile& operator=(const DiskFile&) = delete;
  ~DiskFile();
  bool open(const std::filesystem::path& path);
  std::int64_t size() const { return size_; }
  // Up to `n` bytes from `at`; 0 at the end, -1 on an error.
  std::int64_t read(std::int64_t at, void* out, std::size_t n);

 private:
#ifdef _WIN32
  void* handle_ = nullptr;
#else
  int fd_ = -1;
#endif
  std::int64_t size_ = 0;
};

// Decodes a sound to stereo s16 at its own rate.
class Stream {
 public:
  // nullptr with `why` when it is not a mono or stereo WAV (PCM or the ATRAC3plus of the game's own tracks), Ogg Vorbis or FLAC of 8 to 96 kHz.
  static std::unique_ptr<Stream> open(File file, std::string* why = nullptr);
  // The same from a regular file of the disk, read as it plays and never held whole; at most max_bytes.
  static std::unique_ptr<Stream> open(const std::filesystem::path& path, std::uintmax_t max_bytes, std::string* why = nullptr);
  ~Stream();
  Stream(const Stream&) = delete;
  Stream& operator=(const Stream&) = delete;

  int rate() const;
  double seconds() const;  // how long it is; 0 when the file does not say
  std::string tag(const char* name) const;  // "title", "artist"; empty without one
  // Appends the next decoded frames (two samples each); false at the end.
  bool read(std::vector<std::int16_t>& out);
  bool rewind();
  bool seek(double seconds);

 private:
  bool reopen();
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
  void pause_music(bool paused) { paused_ = paused; }
  void seek_music(double seconds);
  double music_position() const;  // seconds of the playing music, from the start again when it repeats
  double music_seconds() const;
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
    std::size_t played = 0;            // frames of output since the start of the music
  };
  Voice& take();
  void free(Voice& v);
  static void fade_out(Voice& v, int fade_ms);

  std::array<Voice, kVoices> voices_;
  float sound_gain_ = 1.0f, music_gain_ = 1.0f;
  int next_id_ = 0, busy_ = 0;
  bool paused_ = false;
};

}  // namespace gt::sound
