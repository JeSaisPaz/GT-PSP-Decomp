// A sound that takes the place of one of the game's (a mod's, runtime/mod/replace.cpp).
#pragma once

#include <cstdint>

namespace gt::hle {

struct Pcm {
    virtual ~Pcm() = default;
    virtual std::uint32_t samples() const = 0;  // its length at 44.1 kHz, never 0
    // The next `frames` of interleaved stereo; silence past the end.
    virtual void read(std::int16_t *out, std::uint32_t frames) = 0;
    virtual void rewind() = 0;
};

}  // namespace gt::hle
