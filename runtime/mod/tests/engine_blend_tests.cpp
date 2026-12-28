// A car's engine out of recordings (mod/engine_blend.hpp): its note follows the engine, its loops blend without a click.
#include "mod/engine_blend.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <numbers>

using namespace gt::sound;

namespace {

int failures = 0;
#define CHECK(x) \
  do { \
    if (!(x)) { \
      std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #x); \
      ++failures; \
    } \
  } while (0)

// A loop of whole waves of `hz`.
RecordingPtr tone(double hz, int rate = 44100, double level = 12000) {
  auto r = std::make_shared<Recording>();
  r->rate = rate;
  const double wave = rate / hz;
  r->pcm.resize(static_cast<std::size_t>(std::lround(wave * 20)));
  for (std::size_t i = 0; i < r->pcm.size(); ++i)
    r->pcm[i] = static_cast<std::int16_t>(level * std::sin(2 * std::numbers::pi * 20 * static_cast<double>(i) / static_cast<double>(r->pcm.size())));
  return r;
}

// How strong `hz` is, 1 for a tone of the loops' level.
double strength(const std::vector<std::int16_t>& pcm, double hz) {
  double a = 0, b = 0;
  for (std::size_t i = 0; i < pcm.size(); ++i) {
    const double w = 2 * std::numbers::pi * hz * static_cast<double>(i) / 44100, window = 1 - std::cos(2 * std::numbers::pi * static_cast<double>(i) / static_cast<double>(pcm.size()));
    a += pcm[i] * std::cos(w) * window;
    b += pcm[i] * std::sin(w) * window;
  }
  return 2 * std::hypot(a, b) / static_cast<double>(pcm.size()) / (12000 * 0.7);
}

std::vector<std::int16_t> play(EngineBlend& blend, std::size_t frames, float pitch = 1.0f) {
  std::vector<std::int16_t> out(frames);
  for (std::size_t i = 0; i < frames; i += 256) blend.render(out.data() + i, std::min<std::size_t>(256, frames - i), pitch);
  return out;
}

int steepest(const std::vector<std::int16_t>& pcm) {
  int most = 0;
  for (std::size_t i = 1; i < pcm.size(); ++i) most = std::max(most, std::abs(pcm[i] - pcm[i - 1]));
  return most;
}

// An engine that sounds a tenth of its speed on the gas and a hundredth more off it; third gear has a tone of its own.
std::shared_ptr<EngineSounds> engine() {
  auto s = std::make_shared<EngineSounds>();
  s->sets.push_back({0, {{1000, tone(100)}, {3000, tone(300, 32000)}, {6000, tone(600)}}, {{1000, tone(130)}, {6000, tone(780)}}});
  s->sets.push_back({3, {{3000, tone(450)}}, {}});
  return s;
}

}  // namespace

int main() {
  {
    EngineBlend blend(engine());
    CHECK(steepest(play(blend, 4096)) == 0);  // before it is told anything
    for (const float rpm : {600.0f, 1000.0f, 2000.0f, 4500.0f, 6000.0f, 9000.0f}) {
      blend.drive({rpm, 1.0f, 1});
      play(blend, 44100);
      const auto out = play(blend, 22050);
      CHECK(strength(out, rpm / 10) > 0.8);
      CHECK(strength(out, rpm * 0.13) < 0.02);
      CHECK(strength(out, rpm / 10 * 1.1) < 0.02);
    }
    blend.drive({3000, -0.5f, 1});
    play(blend, 44100);
    const auto off = play(blend, 22050);
    CHECK(strength(off, 390) > 0.8 && strength(off, 300) < 0.02);
    CHECK(strength(play(blend, 22050, 1.05f), 390 * 1.05) > 0.8);  // it comes nearer
    blend.drive({3000, 1.0f, 3});
    play(blend, 22050);
    const auto third = play(blend, 22050);
    CHECK(strength(third, 450) > 0.8 && strength(third, 300) < 0.02);
  }
  // Up and down through all loops, the gas on and off, gears changed: never steeper than its tones can be together.
  {
    EngineBlend blend(engine());
    std::vector<std::int16_t> all;
    for (int i = 0; i < 1200; ++i) {
      const float rpm = 3500.0f + 2500.0f * std::sin(static_cast<float>(i) * 0.04f);
      blend.drive({rpm, i / 40 % 2 == 0 ? 1.0f : -1.0f, 1 + i / 100 % 4});
      const auto more = play(blend, 735);
      all.insert(all.end(), more.begin(), more.end());
    }
    const double most = 2 * std::numbers::pi * 780 / 44100 * 12000 * 0.7 * 2;
    CHECK(steepest(all) < most);
    CHECK(steepest(all) > most / 10);
  }
  // A gear change is heard once, and the turbo where the game has one.
  {
    auto s = engine();
    s->shift = tone(2000);
    s->whistle = tone(4410);
    EngineBlend blend(s);
    blend.drive({1000, 1.0f, 1});
    CHECK(strength(play(blend, 4410), 2000) < 0.01);
    blend.drive({1000, 1.0f, 2, 0.5f, 1.2f});
    CHECK(strength(play(blend, 441), 2000) > 0.5);
    play(blend, 22050);
    const auto later = play(blend, 22050);
    CHECK(strength(later, 2000) < 0.01 && std::abs(strength(later, 5292) - 0.5) < 0.05);
    blend.drive({1000, 1.0f, 0, 0.0f, 1.2f});  // out of gear is no change
    play(blend, 22050);
    const auto silent = play(blend, 4410);
    CHECK(strength(silent, 2000) < 0.01 && strength(silent, 5292) < 0.01);
  }
  // A loop that would click is mended, a clean one is left alone.
  {
    const auto clean = tone(441)->pcm;
    auto pcm = clean;
    mend_loop(pcm, 44100);
    CHECK(pcm == clean);
    pcm.resize(pcm.size() - 25);  // it now ends at the bottom of a wave
    const int inside = steepest(pcm);
    CHECK(std::abs(pcm.front() - pcm.back()) > 5 * inside);
    mend_loop(pcm, 44100);
    CHECK(std::abs(pcm.front() - pcm.back()) < 2 * inside);
    std::vector<std::int16_t> tiny(3, 100);
    mend_loop(tiny, 8000);
    CHECK(tiny.size() == 3);
  }
  if (failures == 0) std::puts("engine blend: ok");
  return failures != 0;
}
