// Software mixer behind the sceSasCore HLE (MIT): VAG voices, envelopes and the SPU reverb.
//
// Envelope steps, the 32 silent samples after key-on and the VAG filter table follow results recorded on
// a real PSP (pspautotests tests/audio/sascore *.expected); the reverb is the one psx-spx documents.
#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <vector>

namespace gt::hle {

struct SasEnvelope {
    enum Curve : std::uint8_t { LinearUp, LinearDown, Bent, ExpDown, ExpUp, Direct };
    enum Phase : std::uint8_t { Attack, Decay, Sustain, Release, Off };
    static constexpr std::int32_t kMax = 0x40000000;

    std::array<Curve, 4> curve{LinearUp, LinearDown, LinearDown, LinearDown};  // indexed by Phase
    std::array<std::int32_t, 4> rate{};
    std::int32_t sustain_level = 0;
    std::int32_t height = 0;
    Phase phase = Off;

    // The two 16-bit words of __sceSasSetSimpleADSR, laid out like the SPU voice registers.
    // False for the reserved bit 13 of env2.
    bool set_simple(std::uint32_t env1, std::uint32_t env2);
    void step();
};

class SasReverb {
public:
    void set_type(int type);                      // -1 = off, 0..8 = the SPU presets
    void set_param(int delay, int feedback);      // echo and delay presets only
    // Adds the wet signal of one 44.1 kHz stereo sample to out. The unit runs at half that rate: a real PSP drops
    // every second input sample and leaves every second output sample dry (pspautotests audio/reverb).
    void process(std::int32_t in_l, std::int32_t in_r, std::int32_t vol_l, std::int32_t vol_r, std::int32_t (&out)[2]);

private:
    void configure();
    std::int32_t step(int side, std::int32_t input);

    int type_ = -1, delay_ = 0, feedback_ = 0;
    std::array<std::int32_t, 32> reg_{};
    std::vector<std::int16_t> buffer_;
    std::uint32_t pos_ = 0;
    bool odd_ = false;
};

class Sas {
public:
    // Copies one 16-byte VAG block out of guest memory; false when it cannot be read.
    using ReadBlock = std::function<bool(std::uint32_t addr, std::uint8_t (&block)[16])>;
    static constexpr std::uint32_t kVoices = 32;
    // What a voice plays instead of its data at `vag`: `frames` samples at 44.1 kHz, one channel; null: its data. `round`
    // is the same for all voices mixed together (mod/engine_sound.cpp). Not set without a mod that needs it.
    using Replace = const std::int16_t *(*)(std::uint32_t vag, std::uint32_t pitch, std::uint32_t frames, std::uint32_t round);
    static inline Replace replace = nullptr;

    struct Voice {
        std::uint32_t vag = 0, size = 0;
        bool loop = false;
        std::uint32_t pitch = 0x1000;
        std::int32_t volume[4]{};  // left, right, reverb left, reverb right; 0x1000 = 1
        SasEnvelope env;
        bool muted = false;  // goes its way unheard: a mod's sound plays in its place

        bool playing() const { return env.phase != SasEnvelope::Off; }

    private:
        friend class Sas;
        std::uint32_t wait = 0, offset = 0, loop_offset = 0, frac = 0, next = 28;
        std::int32_t hist[2]{}, from = 0, to = 0;  // decoder state; interpolation runs from -> to
        std::int16_t pcm[28]{};
        std::int32_t heard[4]{};  // the volume a replaced voice has reached
    };

    std::array<Voice, kVoices> voices;
    SasReverb reverb;
    std::int32_t reverb_volume[2]{};
    bool dry = true, wet = false;

    bool key_on(std::uint32_t voice);   // false when it is already playing
    bool key_off(std::uint32_t voice);  // false when it is not playing
    std::uint32_t end_flags() const;    // bit set = voice not playing

    // Mixes `frames` stereo samples. The previous contents of out, scaled by mix_l/mix_r, are added.
    void mix(const ReadBlock &read, std::int16_t *out, std::uint32_t frames, std::int32_t mix_l, std::int32_t mix_r);

private:
    bool advance(Voice &v, const ReadBlock &read);

    std::uint32_t round_ = 0;
};

}  // namespace gt::hle
