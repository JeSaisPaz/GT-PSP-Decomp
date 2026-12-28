#include "hle/sas.hpp"

#include <algorithm>

namespace gt::hle {
namespace {

std::int32_t clamp16(std::int32_t v) { return std::clamp(v, -32768, 32767); }

// Predictors above 4 are not valid VAG; the values are what a real PSP plays for them.
constexpr std::int32_t kFilter[16][2] = {{0, 0},    {60, 0}, {115, 52}, {98, 55}, {122, 60}, {0, 0}, {0, 0},   {52, 0},
                                         {55, 2},   {60, 125}, {0, 0},  {0, 91},  {0, 0},    {2, 216}, {125, 6}, {0, 151}};

// SPU rate field: the step is (7 - n % 4) << shift, halved every 4 values of n; 0x7F never moves.
std::int32_t spu_rate(std::uint32_t n, std::uint32_t shift) {
    if (n == 0x7F) return 0;
    return std::max<std::int32_t>(1, static_cast<std::int32_t>(((7u - (n & 3u)) << shift) >> (n >> 2)));
}

std::int32_t exp_rate(std::uint32_t n) { return n == 0 ? 0x7FFFFFFF : static_cast<std::int32_t>(0x80000000u >> n); }

// Registers 1F801DC0h..1F801DFFh and buffer size in bytes, all nine presets from psx-spx "SPU Reverb Examples"
// (Room, Studio Small, Studio Medium, Studio Large, Hall, Space Echo, Chaos Echo, Delay, Half Echo for pipe). Echo and
// delay take their parameters from the game (as in ps2sdk's libsd); types 6 and 7 are not checked against a PSP, the
// game's recorded runs only use 3 and 4. Offsets count samples here, not the 8-byte units of the PS1: that is what gives
// the levels a real PSP plays (pspautotests audio/reverb/volume).
enum Reg {
    dAPF1, dAPF2, vIIR, vCOMB1, vCOMB2, vCOMB3, vCOMB4, vWALL, vAPF1, vAPF2, mLSAME, mRSAME, mLCOMB1, mRCOMB1, mLCOMB2,
    mRCOMB2, dLSAME, dRSAME, mLDIFF, mRDIFF, mLCOMB3, mRCOMB3, mLCOMB4, mRCOMB4, dLDIFF, dRDIFF, mLAPF1, mRAPF1, mLAPF2,
    mRAPF2, vLIN, vRIN
};
struct Preset {
    std::uint32_t size;
    std::uint16_t reg[32];
};
constexpr Preset kPresets[9] = {
    {0x26C0, {0x007D, 0x005B, 0x6D80, 0x54B8, 0xBED0, 0x0000, 0x0000, 0xBA80, 0x5800, 0x5300, 0x04D6, 0x0333, 0x03F0, 0x0227, 0x0374, 0x01EF,
              0x0334, 0x01B5, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x01B4, 0x0136, 0x00B8, 0x005C, 0x8000, 0x8000}},  // room
    {0x1F40, {0x0033, 0x0025, 0x70F0, 0x4FA8, 0xBCE0, 0x4410, 0xC0F0, 0x9C00, 0x5280, 0x4EC0, 0x03E4, 0x031B, 0x03A4, 0x02AF, 0x0372, 0x0266,
              0x031C, 0x025D, 0x025C, 0x018E, 0x022F, 0x0135, 0x01D2, 0x00B7, 0x018F, 0x00B5, 0x00B4, 0x0080, 0x004C, 0x0026, 0x8000, 0x8000}},  // studio small
    {0x4840, {0x00B1, 0x007F, 0x70F0, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0xB4C0, 0x5280, 0x4EC0, 0x0904, 0x076B, 0x0824, 0x065F, 0x07A2, 0x0616,
              0x076C, 0x05ED, 0x05EC, 0x042E, 0x050F, 0x0305, 0x0462, 0x02B7, 0x042F, 0x0265, 0x0264, 0x01B2, 0x0100, 0x0080, 0x8000, 0x8000}},  // studio medium
    {0x6FE0, {0x00E3, 0x00A9, 0x6F60, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0xA680, 0x5680, 0x52C0, 0x0DFB, 0x0B58, 0x0D09, 0x0A3C, 0x0BD9, 0x0973,
              0x0B59, 0x08DA, 0x08D9, 0x05E9, 0x07EC, 0x04B0, 0x06EF, 0x03D2, 0x05EA, 0x031D, 0x031C, 0x0238, 0x0154, 0x00AA, 0x8000, 0x8000}},  // studio large
    {0xADE0, {0x01A5, 0x0139, 0x6000, 0x5000, 0x4C00, 0xB800, 0xBC00, 0xC000, 0x6000, 0x5C00, 0x15BA, 0x11BB, 0x14C2, 0x10BD, 0x11BC, 0x0DC1,
              0x11C0, 0x0DC3, 0x0DC0, 0x09C1, 0x0BC4, 0x07C1, 0x0A00, 0x06CD, 0x09C2, 0x05C1, 0x05C0, 0x041A, 0x0274, 0x013A, 0x8000, 0x8000}},  // hall
    {0xF6C0, {0x033D, 0x0231, 0x7E00, 0x5000, 0xB400, 0xB000, 0x4C00, 0xB000, 0x6000, 0x5400, 0x1ED6, 0x1A31, 0x1D14, 0x183B, 0x1BC2, 0x16B2,
              0x1A32, 0x15EF, 0x15EE, 0x1055, 0x1334, 0x0F2D, 0x11F6, 0x0C5D, 0x1056, 0x0AE1, 0x0AE0, 0x07A2, 0x0464, 0x0232, 0x8000, 0x8000}},  // space
    {0x18040, {0x0001, 0x0001, 0x7FFF, 0x7FFF, 0x0000, 0x0000, 0x0000, 0x8100, 0x0000, 0x0000, 0x1FFF, 0x0FFF, 0x1005, 0x0005, 0x0000, 0x0000,
               0x1005, 0x0005, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1004, 0x1002, 0x0004, 0x0002, 0x8000, 0x8000}},  // echo
    {0x18040, {0x0001, 0x0001, 0x7FFF, 0x7FFF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1FFF, 0x0FFF, 0x1005, 0x0005, 0x0000, 0x0000,
               0x1005, 0x0005, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1004, 0x1002, 0x0004, 0x0002, 0x8000, 0x8000}},  // delay
    {0x3C00, {0x0017, 0x0013, 0x70F0, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0x8500, 0x5F80, 0x54C0, 0x0371, 0x02AF, 0x02E5, 0x01DF, 0x02B0, 0x01D7,
              0x0358, 0x026A, 0x01D6, 0x011E, 0x012D, 0x00B1, 0x011F, 0x0059, 0x01A0, 0x00E3, 0x0058, 0x0040, 0x0028, 0x0014, 0x8000, 0x8000}},  // pipe
};

}  // namespace

bool SasEnvelope::set_simple(std::uint32_t env1, std::uint32_t env2) {
    if ((env2 & 0x2000u) != 0) return false;
    constexpr Curve kSustain[4] = {LinearUp, LinearDown, Bent, ExpDown};
    curve = {(env1 & 0x8000u) != 0 ? Bent : LinearUp, ExpDown, kSustain[(env2 >> 14) & 3u], (env2 & 0x20u) != 0 ? ExpDown : LinearDown};
    const std::uint32_t release = env2 & 0x1Fu;
    rate[Attack] = spu_rate((env1 >> 8) & 0x7Fu, 26);
    rate[Decay] = exp_rate((env1 >> 4) & 0xFu);
    rate[Sustain] = spu_rate((env2 >> 6) & 0x7Fu, curve[Sustain] == ExpDown ? 24 : 26);
    if (release == 31)
        rate[Release] = 0;
    else if (curve[Release] == ExpDown)
        rate[Release] = exp_rate(release);
    else
        rate[Release] = release == 30 ? kMax : release == 29 ? 1 : 0x10000000 >> release;
    sustain_level = static_cast<std::int32_t>(((env1 & 0xFu) + 1u) << 26);
    return true;
}

void SasEnvelope::step() {
    if (phase == Off) return;
    const std::int64_t r = rate[phase];
    std::int64_t h = height;
    switch (curve[phase]) {
    case LinearUp: h += r; break;
    case LinearDown: h -= r; break;
    case Bent: h += h <= 0x30000000 ? r : r / 4; break;
    case ExpDown: h += (((kMax - h) * r) >> 32) - (r + 3) / 4; break;
    case ExpUp: h += (((kMax - h) * r) >> 32) + 0x4000; break;
    case Direct: h = r; break;
    }
    if (phase == Attack && h >= kMax) phase = Decay;
    else if (phase == Decay && h < sustain_level) phase = Sustain;
    else if (phase == Sustain && h <= 0) phase = Release;
    else if (phase == Release && h <= 0) phase = Off;
    height = static_cast<std::int32_t>(std::clamp<std::int64_t>(h, 0, kMax));
}

void SasReverb::set_type(int type) {
    type_ = type;
    configure();
}

void SasReverb::set_param(int delay, int feedback) {
    delay_ = delay;
    feedback_ = feedback;
    configure();
}

void SasReverb::configure() {
    if (type_ < 0) return;
    const Preset &preset = kPresets[type_];
    for (int i = 0; i < 32; ++i) {
        const bool volume = (i >= vIIR && i <= vAPF2) || i >= vLIN;
        reg_[i] = volume ? static_cast<std::int16_t>(preset.reg[i]) : preset.reg[i];
    }
    if (type_ == 6 || type_ == 7) {
        const std::int32_t delay = (delay_ + 1) * 32;
        reg_[vWALL] = static_cast<std::int16_t>(feedback_ * 0x102);
        reg_[mLSAME] = 2 * delay - reg_[dAPF1];
        reg_[mRSAME] = delay - reg_[dAPF2];
        reg_[dLSAME] = reg_[dRSAME] + delay;
        reg_[mLCOMB1] = reg_[mRCOMB1] + delay;
        reg_[mLAPF1] = reg_[mLAPF2] + delay;
        reg_[mRAPF1] = reg_[mRAPF2] + delay;
    }
    if (buffer_.size() != preset.size / 2) {
        buffer_.assign(preset.size / 2, 0);
        pos_ = 0;
    }
}

// One 22.05 kHz step of the left (0) or right (1) half; reg_ alternates left and right.
std::int32_t SasReverb::step(int side, std::int32_t input) {
    const auto size = static_cast<std::uint32_t>(buffer_.size());
    auto at = [&](std::int32_t offset) -> std::int16_t & { return buffer_[(pos_ + size + static_cast<std::uint32_t>(offset)) % size]; };
    auto mul = [](std::int32_t a, std::int32_t b) { return static_cast<std::int32_t>((static_cast<std::int64_t>(a) * b) >> 15); };
    const auto &r = reg_;
    const std::int32_t in = mul(input, r[vLIN + side]);

    auto reflect = [&](std::int32_t to, std::int32_t from) {
        const std::int32_t old = at(to - 1);
        at(to) = static_cast<std::int16_t>(clamp16(mul(in + mul(at(from), r[vWALL]) - old, r[vIIR]) + old));
    };
    reflect(r[mLSAME + side], r[dLSAME + side]);
    reflect(r[mLDIFF + side], r[dLDIFF + (side ^ 1)]);

    std::int32_t out = mul(at(r[mLCOMB1 + side]), r[vCOMB1]) + mul(at(r[mLCOMB2 + side]), r[vCOMB2]) +
                       mul(at(r[mLCOMB3 + side]), r[vCOMB3]) + mul(at(r[mLCOMB4 + side]), r[vCOMB4]);
    auto all_pass = [&](std::int32_t to, std::int32_t delay, std::int32_t volume) {
        const std::int32_t old = at(to - delay);
        out = clamp16(out - mul(old, volume));
        at(to) = static_cast<std::int16_t>(out);
        out = mul(out, volume) + old;
    };
    all_pass(r[mLAPF1 + side], r[dAPF1], r[vAPF1]);
    all_pass(r[mLAPF2 + side], r[dAPF2], r[vAPF2]);
    return clamp16(out);
}

void SasReverb::process(std::int32_t in_l, std::int32_t in_r, std::int32_t vol_l, std::int32_t vol_r, std::int32_t (&out)[2]) {
    const std::int32_t in[2] = {in_l, in_r}, vol[2] = {vol_l, vol_r};
    odd_ = !odd_;
    if (type_ >= 0 && !odd_) return;
    for (int side = 0; side < 2; ++side)
        out[side] += type_ < 0 ? (in[side] * vol[side]) >> 12 : (step(side, clamp16(in[side] >> 2)) * vol[side]) >> 11;
    if (type_ >= 0) pos_ = (pos_ + 1) % static_cast<std::uint32_t>(buffer_.size());
}

bool Sas::key_on(std::uint32_t voice) {
    Voice &v = voices[voice];
    if (v.playing()) return false;
    v.env.phase = SasEnvelope::Attack;
    v.env.height = 0;
    v.wait = 32;
    v.offset = v.loop_offset = v.frac = 0;
    v.next = 28;
    v.hist[0] = v.hist[1] = v.from = v.to = 0;
    return true;
}

bool Sas::key_off(std::uint32_t voice) {
    if (!voices[voice].playing()) return false;
    voices[voice].env.phase = SasEnvelope::Release;
    return true;
}

std::uint32_t Sas::end_flags() const {
    std::uint32_t flags = 0;
    for (std::uint32_t i = 0; i < kVoices; ++i)
        if (!voices[i].playing()) flags |= 1u << i;
    return flags;
}

// Moves the interpolation window one source sample on; false at the end of the voice's data.
bool Sas::advance(Voice &v, const ReadBlock &read) {
    if (v.next == 28) {
        std::uint8_t block[16];
        if (v.offset >= v.size || !read(v.vag + v.offset, block) || block[1] == 7) return false;
        const std::uint32_t shift = block[0] & 15u;
        const auto &filter = kFilter[block[0] >> 4];
        for (int i = 0; i < 28; ++i) {
            const std::uint32_t nibble = (block[2 + i / 2] >> (i % 2 * 4)) & 15u;
            const std::int32_t sample = clamp16((static_cast<std::int16_t>(nibble << 12) >> shift) +
                                                ((v.hist[0] * filter[0] - v.hist[1] * filter[1]) >> 6));
            v.hist[1] = v.hist[0];
            v.hist[0] = sample;
            v.pcm[i] = static_cast<std::int16_t>(sample);
        }
        if (block[1] == 6) v.loop_offset = v.offset;
        v.offset = block[1] == 3 && v.loop ? v.loop_offset : v.offset + 16;
        v.next = 0;
    }
    v.from = v.to;
    v.to = v.pcm[v.next++];
    return true;
}

void Sas::mix(const ReadBlock &read, std::int16_t *out, std::uint32_t frames, std::int32_t mix_l, std::int32_t mix_r) {
    std::vector<std::array<std::int32_t, 4>> bus(frames);
    ++round_;
    for (Voice &v : voices) {
        if (const std::int16_t *other = replace && v.playing() ? replace(v.vag, v.pitch, frames, round_) : nullptr) {
            // The volume glides: the game sets it in steps, which a clear tone would crackle with.
            if (v.wait != 0) std::copy(std::begin(v.volume), std::end(v.volume), v.heard);
            v.wait = 0;
            for (std::uint32_t i = 0; i < frames && v.playing(); ++i) {
                const std::int32_t level = (v.env.height + 0x4000) >> 15;
                const std::int32_t sample = (other[i] * level + 0x4000) >> 15;
                for (int c = 0; c < 4; ++c) {
                    const std::int32_t to = v.volume[c] - v.heard[c];
                    bus[i][c] += (sample * (v.heard[c] + to * static_cast<std::int32_t>(i) / static_cast<std::int32_t>(frames))) >> 12;
                }
                v.env.step();
            }
            std::copy(std::begin(v.volume), std::end(v.volume), v.heard);
            continue;
        }
        for (std::uint32_t i = 0; i < frames && v.playing(); ++i) {
            if (v.wait != 0) {  // the first sample of the voice is loaded with the last silent one
                if (--v.wait == 0 && !advance(v, read)) v.env.phase = SasEnvelope::Off;
                continue;
            }
            const std::int32_t level = (v.env.height + 0x4000) >> 15;
            const std::int32_t source = v.from - (((v.from - v.to) * static_cast<std::int32_t>(v.frac)) >> 12);
            const std::int32_t sample = (source * level + 0x4000) >> 15;
            for (int c = 0; c < 4 && !v.muted; ++c) bus[i][c] += (sample * v.volume[c]) >> 12;
            v.env.step();
            v.frac += v.pitch;
            for (; v.frac >= 0x1000u; v.frac -= 0x1000u)
                if (!advance(v, read)) {
                    v.env.phase = SasEnvelope::Off;
                    v.env.height = 0;
                    break;
                }
        }
    }
    for (std::uint32_t i = 0; i < frames; ++i, out += 2) {
        std::int32_t sum[2] = {(out[0] * mix_l) >> 12, (out[1] * mix_r) >> 12};
        if (dry) {
            sum[0] += bus[i][0];
            sum[1] += bus[i][1];
        }
        if (wet) reverb.process(bus[i][2], bus[i][3], reverb_volume[0], reverb_volume[1], sum);
        out[0] = static_cast<std::int16_t>(clamp16(sum[0]));
        out[1] = static_cast<std::int16_t>(clamp16(sum[1]));
    }
}

}  // namespace gt::hle
