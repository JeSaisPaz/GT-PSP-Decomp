// Audio output: SDL3 audio stream device the HLE audio layer pushes S16 PCM
// into. No decoding. MIT licensed; see THIRD_PARTY.md / LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

struct SDL_AudioStream;

namespace gt {

class AudioOutput {
 public:
    AudioOutput() = default;
    ~AudioOutput();
    AudioOutput(const AudioOutput &) = delete;
    AudioOutput &operator=(const AudioOutput &) = delete;

    // Opens the default playback device with a stream accepting interleaved
    // signed 16-bit PCM at sample_rate/channels. Device conversion/resampling
    // is handled by SDL. Returns false on failure.
    bool open(uint32_t sample_rate = 44100, uint32_t channels = 2);
    void close();
    bool is_open() const;

    // Queues interleaved S16 PCM. Non-blocking: copies the samples, or drops
    // the whole block if the queue already holds 200 ms. An empty queue first gets
    // 60 ms of silence, so a frame that comes late does not leave a gap.
    bool push(const int16_t *samples, size_t frames);

    uint32_t queued_bytes() const;
    void flush();

 private:
    SDL_AudioStream *stream_ = nullptr;
    uint32_t sample_rate_ = 0;
    uint32_t channels_ = 0;
    uint32_t max_queued_bytes_ = 0;
};

} // namespace gt
