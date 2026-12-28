#include "mod/engine_blend.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <numbers>

namespace gt::sound {
namespace {

constexpr std::size_t kBlock = 64;  // samples between two looks at engine speed and loudness; both glide in between
constexpr float kLevel = 0.7f;      // so that several loops together stay below the top

// The part of the way to the target that a block covers, for a glide of about `seconds`.
float glide(float seconds) { return 1.0f - std::exp(-static_cast<float>(kBlock) / kEngineRate / seconds); }

// Four samples around `at`, a curve through the middle two. The loop goes round.
float sample(const std::vector<std::int16_t>& pcm, double at, bool round) {
  const std::size_t n = pcm.size(), i = static_cast<std::size_t>(at);
  const float x = static_cast<float>(at - static_cast<double>(i));
  const auto get = [&](std::size_t k) { return k < n ? static_cast<float>(pcm[k]) : round ? static_cast<float>(pcm[k % n]) : 0.0f; };
  const float a = i > 0 ? get(i - 1) : round ? get(n - 1) : 0.0f, b = get(i), c = get(i + 1), d = get(i + 2);
  return b + 0.5f * x * (c - a + x * (2.0f * a - 5.0f * b + 4.0f * c - d + x * (3.0f * (b - c) + d - a)));
}

void forward(double& at, double step, std::size_t n) {
  at += step;
  if (at >= static_cast<double>(n)) at = std::fmod(at, static_cast<double>(n));
}

}  // namespace

void mend_loop(std::vector<std::int16_t>& pcm, int rate) {
  const std::size_t n = pcm.size(), over = std::min<std::size_t>(static_cast<std::size_t>(rate) / 100, n / 4);
  if (over < 8) return;
  // The step from the last sample to the first against the largest one inside.
  int most = 0;
  for (std::size_t i = 1; i < n; ++i) most = std::max(most, std::abs(pcm[i] - pcm[i - 1]));
  if (std::abs(pcm[0] - pcm[n - 1]) <= most) return;
  for (std::size_t i = 0; i < over; ++i) {
    const float in = static_cast<float>(i) / static_cast<float>(over);
    pcm[i] = static_cast<std::int16_t>(std::lrint(static_cast<float>(pcm[i]) * in + static_cast<float>(pcm[n - over + i]) * (1.0f - in)));
  }
  pcm.resize(n - over);
}

EngineBlend::EngineBlend(std::shared_ptr<const EngineSounds> sounds) : sounds_(std::move(sounds)) {
  for (const auto& set : sounds_->sets) {
    first_.push_back(tracks_.size());
    for (const auto* list : {&set.on, &set.off})
      for (const auto& loop : *list) tracks_.push_back({&loop});
  }
}

void EngineBlend::drive(const Drive& now) {
  if (started_ && now.gear != now_.gear && now.gear > 0 && sounds_->shift) shift_ = {sounds_->shift.get(), 0.0, 1.0f};
  now_ = now;
  std::size_t set = 0;
  for (std::size_t i = 1; i < sounds_->sets.size(); ++i)
    if (sounds_->sets[i].gear == now.gear) set = i;
  if (!started_) {
    started_ = true;
    rpm_ = now.rpm;
    set_ = before_ = set;
  } else if (set != set_) {
    before_ = set_;
    set_ = set;
    changed_ = 0.0f;
  }
}

void EngineBlend::blow_off(float level) {
  if (sounds_->blow_off) blow_off_ = {sounds_->blow_off.get(), 0.0, level};
}

// Adds what the loops of a set are to be heard with: the two next to the engine speed, equally loud together.
void EngineBlend::aim(std::size_t set, float weight, float on) {
  const auto& s = sounds_->sets[set];
  const float quarter = std::numbers::pi_v<float> / 2.0f;
  std::size_t first = first_[set];
  const auto list = [&](const std::vector<EngineLoopSound>& loops, float gain) {
    std::size_t up = 0;
    while (up < loops.size() && loops[up].rpm < rpm_) ++up;
    if (up == 0 || up == loops.size()) {
      if (!loops.empty()) tracks_[first + (up == 0 ? 0 : up - 1)].wanted += gain;
    } else {
      const float part = (rpm_ - loops[up - 1].rpm) / (loops[up].rpm - loops[up - 1].rpm);
      tracks_[first + up - 1].wanted += gain * std::cos(part * quarter);
      tracks_[first + up].wanted += gain * std::sin(part * quarter);
    }
    first += loops.size();
  };
  if (s.off.empty()) {
    list(s.on, weight * (0.6f + 0.4f * on));  // off the gas the same sound is quieter
  } else {
    list(s.on, weight * std::sin(on * quarter));
    list(s.off, weight * std::cos(on * quarter));
  }
}

void EngineBlend::block(float* out, std::size_t frames, float pitch) {
  static const float kSpeed = glide(0.02f), kLoad = glide(0.03f), kLoud = glide(0.05f);
  rpm_ += (now_.rpm - rpm_) * kSpeed;
  on_ += (std::clamp((now_.load + 0.05f) / 0.35f, 0.0f, 1.0f) - on_) * kLoad;
  changed_ = std::min(1.0f, changed_ + static_cast<float>(kBlock) / kEngineRate / 0.06f);
  const float quarter = std::numbers::pi_v<float> / 2.0f;
  for (Track& t : tracks_) t.wanted = 0.0f;
  aim(set_, std::sin(changed_ * quarter), on_);
  if (changed_ < 1.0f) aim(before_, std::cos(changed_ * quarter), on_);

  for (Track& t : tracks_) {
    if (t.gain == 0.0f && t.wanted == 0.0f) continue;
    const Recording& r = *t.loop->sound;
    const double step = static_cast<double>(rpm_ / t.loop->rpm * pitch) * r.rate / kEngineRate;
    const float more = (t.wanted - t.gain) / static_cast<float>(kBlock);
    for (std::size_t i = 0; i < frames; ++i) {
      t.gain += more;
      out[i] += sample(r.pcm, t.at, true) * t.gain;
      forward(t.at, step, r.pcm.size());
    }
    if (frames == kBlock) t.gain = t.wanted;
  }
  if (sounds_->whistle) {
    const Recording& r = *sounds_->whistle;
    const float from = whistle_;
    whistle_ += (now_.whistle - whistle_) * kLoud;
    whistle_pitch_ += (now_.whistle_pitch - whistle_pitch_) * kLoud;
    if (from > 1e-4f || whistle_ > 1e-4f)
      for (std::size_t i = 0; i < frames; ++i) {
        out[i] += sample(r.pcm, whistle_at_, true) * (from + (whistle_ - from) * static_cast<float>(i) / static_cast<float>(kBlock));
        forward(whistle_at_, static_cast<double>(whistle_pitch_ * pitch) * r.rate / kEngineRate, r.pcm.size());
      }
  }
  for (Shot* shot : {&shift_, &blow_off_}) {
    if (shot->sound == nullptr) continue;
    const double step = static_cast<double>(pitch) * shot->sound->rate / kEngineRate;
    for (std::size_t i = 0; i < frames && shot->at < static_cast<double>(shot->sound->pcm.size()); ++i, shot->at += step)
      out[i] += sample(shot->sound->pcm, shot->at, false) * shot->level;
    if (shot->at >= static_cast<double>(shot->sound->pcm.size())) *shot = {};
  }
}

void EngineBlend::render(std::int16_t* out, std::size_t frames, float pitch) {
  while (frames > 0) {
    float mixed[kBlock] = {};
    const std::size_t n = std::min(frames, kBlock);
    if (started_) block(mixed, n, pitch);
    for (std::size_t i = 0; i < n; ++i) out[i] = static_cast<std::int16_t>(std::clamp(mixed[i] * kLevel, -32768.0f, 32767.0f));
    out += n;
    frames -= n;
  }
}

}  // namespace gt::sound
