// Mods' own sounds: WAV and Ogg Vorbis decoded, resampled and added to the game's sound; volumes, the voice
// limit, music with fades and loops, and files that are no sounds.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <string>

#include "mod/sound_mixer.hpp"

using namespace gt::sound;

static int g_failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); ++g_failures; } } while (0)

static File bytes(std::string s) { return std::make_shared<const std::vector<std::uint8_t>>(s.begin(), s.end()); }

static std::string le(std::uint32_t v, int n) {
  std::string s;
  for (int i = 0; i < n; ++i) s += static_cast<char>(v >> (8 * i));
  return s;
}

// A mono 16 bit WAV holding `value` for `frames` frames.
static File wav(int frames, int value, int rate = 44100, int channels = 1) {
  const std::uint32_t data = static_cast<std::uint32_t>(frames * channels * 2);
  std::string s = "RIFF" + le(36 + data, 4) + "WAVEfmt " + le(16, 4) + le(1, 2) + le(channels, 2) + le(rate, 4) +
                  le(rate * channels * 2, 4) + le(channels * 2, 2) + le(16, 2) + "data" + le(data, 4);
  for (int i = 0; i < frames * channels; ++i) s += le(static_cast<std::uint16_t>(value), 2);
  return bytes(std::move(s));
}

static std::vector<std::int16_t> run(Mixer& m, std::size_t frames, std::int16_t game = 0) {
  std::vector<std::int16_t> out(2 * frames, game);
  for (std::size_t at = 0; at < frames; at += 512) m.mix(out.data() + 2 * at, std::min<std::size_t>(512, frames - at));
  return out;
}

int main(int argc, char** argv) {
  const std::string data = argc > 1 ? argv[1] : std::string(GT_REPO_ROOT) + "/runtime/mod/tests/data";
  std::string why;

  auto clip = decode(wav(1000, 1000), &why);
  CHECK(clip && clip->rate == 44100 && clip->pcm.size() == 2000 && clip->pcm[0] == 1000 && clip->pcm[1] == 1000);

  Mixer m;
  CHECK(run(m, 100, 7)[5] == 7);  // nothing playing: the game's sound is left as it is
  CHECK(m.play(clip, 1.0f, 0) > 0);
  auto out = run(m, 2000, 100);
  CHECK(out[0] == 1100 && out[2 * 998] == 1100 && out[2 * 1001] == 100 && m.voices() == 0);
  m.set_gains(0.5f, 1.0f);
  m.play(clip, 0.5f, 0);
  CHECK(run(m, 10)[0] == 250);
  m.stop_all();
  m.set_gains(1.0f, 1.0f);

  // Saturation, not wrapping.
  auto loud = decode(wav(100, 30000), &why);
  m.play(loud, 1.0f, 0);
  m.play(loud, 1.0f, 0);
  CHECK(run(m, 10, 20000)[0] == 32767);
  m.stop_all();

  // Sixteen voices: the oldest gives way, and 200 in a row leave none behind.
  int first = m.play(clip, 1.0f, 1);
  for (int i = 1; i < 200; ++i) m.play(clip, 1.0f, 1);
  CHECK(m.voices() == kVoices && !m.stop(first) && m.stop(200 + first - 1));
  run(m, 2000);
  CHECK(m.voices() == 0);

  // Half the rate: twice as long.
  auto slow = decode(wav(500, 1000, 22050), &why);
  CHECK(slow && slow->rate == 22050);
  m.play(slow, 1.0f, 0);
  out = run(m, 1200);
  CHECK(out[2 * 990] == 1000 && out[2 * 1010] == 0);

  // Music: loops, fades in and out, follows the music volume, one at a time.
  CHECK(!m.music_playing() && m.music_owner() == -1);
  m.music(Stream::open(wav(300, 8000)), true, 0, 1.0f, 3);
  out = run(m, 2000);
  CHECK(out[0] == 8000 && out[2 * 299] == 8000 && out[2 * 1999] == 8000);
  CHECK(m.music_playing() && m.music_owner() == 3);
  m.set_gains(1.0f, 0.25f);
  CHECK(run(m, 4)[0] == 2000);
  m.set_gains(1.0f, 1.0f);
  m.stop_music(100);
  CHECK(!m.music_playing() && m.voices() == 1);
  out = run(m, 8000);
  CHECK(std::abs(out[2 * 2205] - 4000) < 40 && out[2 * 4420] == 0 && m.voices() == 0);
  m.music(Stream::open(wav(300, 8000)), false, 100, 1.0f, 3);
  out = run(m, 2000);
  CHECK(out[0] == 0 && out[2 * 100] > 0 && out[2 * 299] < 8000 && out[2 * 400] == 0 && !m.music_playing() && m.voices() == 0);
  m.music(Stream::open(wav(3000, 8000)), true, 0, 1.0f, 3);
  m.music(Stream::open(wav(3000, 4000)), true, 0, 1.0f, 4);
  CHECK(m.voices() == 1 && m.music_owner() == 4 && run(m, 4)[0] == 4000);
  m.play(clip, 1.0f, 3);
  m.stop_owner(4);
  CHECK(!m.music_playing() && m.voices() == 1);
  m.stop_all();
  // A looping file with one frame ends nowhere and hangs nothing.
  m.music(Stream::open(wav(1, 500)), true, 0, 1.0f, 0);
  run(m, 2000);
  m.stop_all();

  // Ogg Vorbis: a 440 Hz tone of half a second at 22.05 kHz.
  std::ifstream in(data + "/tone440.ogg", std::ios::binary);
  const std::string ogg{std::istreambuf_iterator<char>(in), {}};
  auto tone = decode(bytes(ogg), &why);
  CHECK(tone && tone->rate == 22050);
  if (tone) {
    CHECK(std::llabs(static_cast<long long>(tone->pcm.size() / 2) - 11025) < 600);
    int crossings = 0, peak = 0;
    for (std::size_t i = 1; i < tone->pcm.size() / 2; ++i) {
      crossings += (tone->pcm[2 * i] >= 0) != (tone->pcm[2 * i - 2] >= 0);
      peak = std::max(peak, std::abs(static_cast<int>(tone->pcm[2 * i])));
    }
    CHECK(std::abs(crossings - 440) < 20 && peak > 2500 && peak < 6000);
  }
  m.music(Stream::open(bytes(ogg)), true, 0, 1.0f, 0);
  out = run(m, 44100 * 2);
  CHECK(std::any_of(out.end() - 2000, out.end(), [](int v) { return std::abs(v) > 1000; }));
  m.stop_all();

  // What is no sound says why, and nothing else happens.
  for (const File& bad : {bytes(""), bytes("hello, not a sound at all"), bytes(ogg.substr(0, 100)), bytes("RIFF"),
                          wav(10, 1, 44100, 6), wav(10, 1, 192000), wav(0, 0)}) {
    why.clear();
    CHECK(!decode(bad, &why) && !why.empty());
  }
  CHECK(!decode(wav(8000 * 61, 1, 8000), &why) && why.find("60 seconds") != std::string::npos);
  std::srand(1);
  for (int round = 0; round < 300; ++round) {  // damaged files
    std::string s = ogg;
    for (int k = 0; k < 8; ++k) s[std::rand() % s.size()] = static_cast<char>(std::rand());
    decode(bytes(s.substr(0, 200 + std::rand() % (s.size() - 200))), &why);
  }

  if (g_failures) return std::fprintf(stderr, "sound_mixer_tests: %d failure(s)\n", g_failures), 1;
  std::printf("sound_mixer_tests: ok\n");
  return 0;
}
