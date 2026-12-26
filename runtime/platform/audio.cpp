#include "platform/audio.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <iterator>
#include <limits>

namespace gt {
namespace {
constexpr uint32_t kReserveMs = 60;
}

AudioOutput::~AudioOutput() { close(); }

bool AudioOutput::open(uint32_t sample_rate, uint32_t channels) {
    close();
    if (sample_rate == 0 || channels == 0 || channels > 8) return false;
    if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) return false;
    SDL_AudioSpec spec{};
    spec.format = SDL_AUDIO_S16;
    spec.channels = static_cast<int>(channels);
    spec.freq = static_cast<int>(sample_rate);
    SDL_AudioStream *stream =
        SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
    if (stream == nullptr) return false;
    SDL_ResumeAudioStreamDevice(stream);
    stream_ = stream;
    sample_rate_ = sample_rate;
    channels_ = channels;
    const uint64_t bytes_per_second =
        static_cast<uint64_t>(sample_rate) * channels * sizeof(int16_t);
    const uint64_t cap = bytes_per_second * 200u / 1000u;
    max_queued_bytes_ = static_cast<uint32_t>(
        std::min<uint64_t>(cap, std::numeric_limits<uint32_t>::max()));
    return true;
}

void AudioOutput::close() {
    if (stream_ == nullptr) return;
    SDL_DestroyAudioStream(stream_);
    stream_ = nullptr;
    max_queued_bytes_ = 0;
}

bool AudioOutput::is_open() const { return stream_ != nullptr; }

bool AudioOutput::push(const int16_t *samples, size_t frames) {
    if (stream_ == nullptr || samples == nullptr || frames == 0) return false;
    const uint64_t bytes = static_cast<uint64_t>(frames) * channels_ * sizeof(int16_t);
    if (bytes > std::numeric_limits<int>::max()) return false;
    const uint32_t queued = queued_bytes();
    if (queued + bytes > max_queued_bytes_) return false;
    if (queued == 0) {
        // The game delivers sound just in time, so without a reserve every late frame is a gap. Start, and
        // start again after running dry, with some silence in front.
        static constexpr int16_t kSilence[2048] = {};
        const auto reserve = static_cast<size_t>(sample_rate_) * channels_ * kReserveMs / 1000u;
        for (size_t left = reserve; left > 0;) {
            const size_t n = std::min(left, std::size(kSilence));
            SDL_PutAudioStreamData(stream_, kSilence, static_cast<int>(n * sizeof(int16_t)));
            left -= n;
        }
    }
    return SDL_PutAudioStreamData(stream_, samples, static_cast<int>(bytes));
}

uint32_t AudioOutput::queued_bytes() const {
    if (stream_ == nullptr) return 0;
    const int queued = SDL_GetAudioStreamQueued(stream_);
    return queued > 0 ? static_cast<uint32_t>(queued) : 0u;
}

void AudioOutput::flush() {
    if (stream_ != nullptr) SDL_ClearAudioStream(stream_);
}

} // namespace gt
