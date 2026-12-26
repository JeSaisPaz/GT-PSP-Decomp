// SAS mixer against results recorded on a real PSP (pspautotests tests/audio/sascore/{adsrcurve,vag}.expected and
// audio/reverb/{volume,upsample}.expected).
#include "hle/sas.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

using namespace gt::hle;

namespace {

int g_failed = 0;

void check(bool ok, const char *what) {
    if (!ok) {
        std::printf("FAIL %s\n", what);
        ++g_failed;
    }
}

// Runs one phase of an envelope for `samples` steps and returns the height.
std::int32_t height_after(SasEnvelope::Curve attack, std::int32_t rate, int samples) {
    SasEnvelope env;
    env.curve = {attack, SasEnvelope::LinearDown, SasEnvelope::LinearDown, SasEnvelope::Direct};
    env.rate = {rate, 1, 1, 0};
    env.phase = SasEnvelope::Attack;
    for (int i = 0; i < samples; ++i) env.step();
    return env.height;
}

void envelopes() {
    // 64-sample grains, the first 32 samples silent: grain n ends after 64 n - 32 steps.
    check(height_after(SasEnvelope::LinearUp, 0x1000000, 32) == 0x20000000, "linear attack, grain 1");
    check(height_after(SasEnvelope::LinearUp, 0x1000000, 96) == 0x3fffffe0, "linear attack into decay, grain 2");
    check(height_after(SasEnvelope::Bent, 0x100000, 12 * 64 + 32) == 0x308c0000, "bent attack past the knee");
    check(height_after(SasEnvelope::Bent, 0x100000, 28 * 64 + 32) == 0x3fffffdd, "bent attack into decay");
    check(height_after(SasEnvelope::ExpUp, 0x5, 32) == 0x00080020, "exponential attack, slowest");
    check(height_after(SasEnvelope::ExpUp, 0x100000, 32) == 0x00877c84, "exponential attack, grain 1");
    check(height_after(SasEnvelope::ExpUp, 0x100000, 63 * 64 + 32) == 0x2aca7d41, "exponential attack, grain 64");

    SasEnvelope env;
    check(!env.set_simple(0, 0x2000), "reserved envelope bit is an error");
    check(env.set_simple(0x80ff, 0x9fe0) && env.curve[SasEnvelope::Sustain] == SasEnvelope::Bent && env.rate[SasEnvelope::Sustain] == 0,
          "sustain that holds");
}

using Pcm = std::vector<std::int16_t>;

// Plays 16 blocks of the recorded test pattern and returns the left channel.
Pcm play(int predictor, int flags, bool &ended, bool loop = true) {
    std::uint8_t data[0x100];
    for (int i = 0; i < 0x100; i += 0x10) {
        data[i] = static_cast<std::uint8_t>(predictor << 4 | i >> 4);
        data[i + 1] = static_cast<std::uint8_t>(i == 0 ? 0 : flags);
        for (int j = 2; j < 0x10; ++j) data[i + j] = static_cast<std::uint8_t>(j << 4 | 3);
    }
    Sas sas;
    Sas::Voice &v = sas.voices[0];
    v.size = sizeof data;
    v.loop = loop;
    v.volume[0] = 0x1000;
    v.env.rate = {SasEnvelope::kMax, 0, 0, 0};
    v.env.curve = {SasEnvelope::LinearUp, SasEnvelope::LinearUp, SasEnvelope::LinearUp, SasEnvelope::Direct};
    check(sas.key_on(0) && !sas.key_on(0), "key on twice is an error");
    Pcm out(1024, 0x55);
    sas.mix([&](std::uint32_t addr, std::uint8_t (&block)[16]) {
        std::memcpy(block, data + addr, 16);
        return true;
    }, out.data(), 512, 0, 0);
    ended = (sas.end_flags() & 1u) != 0;
    for (std::size_t i = 0; i < 512; ++i) out[i] = out[2 * i];
    return out;
}

void vag() {
    const struct { int predictor; std::uint16_t pcm[8]; } rows[] = {
        {0x0, {0x0000, 0x3000, 0x2000, 0x3000, 0x3000, 0x3000, 0x4000, 0x3000}},
        {0x1, {0x0000, 0x3000, 0x4d00, 0x7830, 0x7fff, 0x7fff, 0x7fff, 0x7fff}},
        {0x2, {0x0000, 0x3000, 0x7640, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff}},
        {0x9, {0x0000, 0x3000, 0x4d00, 0x1a70, 0xb265, 0xb39b, 0x7fff, 0x7fff}},
        {0xb, {0x0000, 0x3000, 0x2000, 0xebc0, 0x0280, 0x4ccb, 0x3c72, 0xc2cf}},
    };
    bool ended = false;
    for (const auto &row : rows) {
        const Pcm pcm = play(row.predictor, 0, ended);
        for (int i = 0; i < 8; ++i) check(pcm[32 + i] == static_cast<std::int16_t>(row.pcm[i]), "VAG samples 0x20-0x27");
        check(ended, "voice ends with its data");
    }
    play(0, 3, ended);
    check(!ended, "flag 3 loops");
    play(0, 7, ended);
    check(ended, "flag 7 ends");
}

// Level of the left channel, every second sample, as a multiple of a constant input (dry + reverb).
double level(int type) {
    SasReverb reverb;
    reverb.set_type(type);
    double sum = 0;
    for (int i = 0; i < 28928; ++i) {
        std::int32_t out[2] = {16384, 16384};
        reverb.process(16384, 16384, 0x1000, 0x1000, out);
        if (type >= 0 && i % 2 == 1) check(out[0] == 16384, "odd samples stay dry");
        if (i >= 12544 && i % 2 == 0) sum += static_cast<double>(out[0]) * out[0];
    }
    return std::sqrt(sum / 8192) / 16384;
}

void reverb() {
    check(std::abs(level(-1) - 2) < 0.04, "reverb off passes the send through");
    for (int type = 0; type < 9; ++type) {
        const double l = level(type);
        check((std::abs(l - 1) <= 0.02) == (type == 5) && std::abs(l - 2) > 0.04, "reverb level per type");
    }
}

}  // namespace

int main() {
    envelopes();
    vag();
    reverb();
    std::printf("%s\n", g_failed == 0 ? "ok" : "failed");
    return g_failed != 0;
}
