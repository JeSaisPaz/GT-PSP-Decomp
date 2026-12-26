// One VAG voice and one ATRAC3plus file of the game's own, read from an extracted GT.VOL (skipped without it).
#include "hle/atrac3p.hpp"
#include "hle/sas.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

using namespace gt::hle;

namespace {

using Bytes = std::vector<std::uint8_t>;
using Pcm = std::vector<std::int16_t>;

void check(bool ok, const char *what) {
    if (ok) return;
    std::printf("FAIL %s\n", what);
    std::exit(1);
}

Bytes load(const char *name) {
    std::ifstream in(std::string(GT_REPO_ROOT "/extracted/vol/") + name, std::ios::binary);
    if (!in) {
        std::printf("skipped: no extracted/vol/%s\n", name);
        std::exit(77);
    }
    return Bytes(std::istreambuf_iterator<char>(in), {});
}

double rms(const Pcm &pcm) {
    double sum = 0;
    for (const std::int16_t v : pcm) sum += static_cast<double>(v) * v;
    return std::sqrt(sum / static_cast<double>(pcm.size()));
}

// An engine sample: 4-bit data at 0x130, 0x4A98 samples of which the last 0x4A98 - 0xE0 repeat.
void engine_voice() {
    const Bytes bank = load("carsound/normal2/51804");
    constexpr std::uint32_t kData = 0x130, kSamples = 0x4A98, kLoopStart = 0xE0;
    Sas sas;
    Sas::Voice &v = sas.voices[3];
    v.vag = kData;
    v.size = kSamples / 28 * 16;
    v.loop = true;
    v.volume[1] = 0x1000;
    check(v.env.set_simple(0x80ff, 0x9fe0), "envelope the game uses");
    sas.key_on(3);
    Pcm out(3 * kSamples * 2);
    sas.mix([&](std::uint32_t addr, std::uint8_t (&block)[16]) {
        std::memcpy(block, bank.data() + addr, 16);
        return true;
    }, out.data(), 3 * kSamples, 0, 0);
    check(sas.voices[3].playing(), "engine voice keeps looping");
    Pcm right;
    for (std::size_t i = 0; i < out.size(); i += 2) {
        check(out[i] == 0, "left channel is silent");
        right.push_back(out[i + 1]);
    }
    check(rms(right) > 500, "engine voice is audible");
    int worst = 0;
    for (std::size_t i = kSamples; i + kSamples - kLoopStart < right.size(); ++i)
        worst = std::max(worst, std::abs(right[i] - right[i + kSamples - kLoopStart]));
    check(worst <= 1, "engine voice repeats exactly");
    check(sas.key_off(3) && !sas.voices[4].playing(), "key off");
    Pcm tail(2 * 2048);
    sas.mix([&](std::uint32_t addr, std::uint8_t (&block)[16]) {
        std::memcpy(block, bank.data() + addr, 16);
        return true;
    }, tail.data(), 2048, 0, 0);
    check(!sas.voices[3].playing() && tail.back() == 0, "fast release ends the voice");
}

// Plays `total` samples through a buffer of `capacity` bytes, streaming the rest as the game does.
Pcm play(const Bytes &file, std::uint32_t capacity, int loops, std::size_t total) {
    Atrac3p a;
    check(a.open(file.data(), std::min<std::uint32_t>(capacity, static_cast<std::uint32_t>(file.size()))) == Atrac3p::kOk, "open");
    check(a.set_loops(loops) == Atrac3p::kOk, "file loops");
    Pcm out;
    std::int16_t frame[2 * Atrac3p::kFrameSamples];
    const std::int32_t threshold = a.remaining_frames() / 2;
    bool finished = false;
    while (!finished && out.size() < total * 2) {
        std::uint32_t samples = 0;
        check(a.decode(frame, samples, finished) == Atrac3p::kOk, "decode");
        out.insert(out.end(), frame, frame + samples * 2);
        if (const std::int32_t left = a.remaining_frames(); left > 0 && left < threshold) {
            const Atrac3p::Request r = a.request();
            check(r.buffer_offset + r.bytes <= capacity && r.file_offset + r.bytes <= file.size(), "request stays inside buffer and file");
            check(a.add(file.data() + r.file_offset, r.bytes) == Atrac3p::kOk, "add");
        }
    }
    return out;
}

void music() {
    const Bytes file = load("sound_gt/track/0198.at3");
    constexpr std::size_t kSamples = 701439, kLoopStart = 3148 - 2705;
    const Pcm once = play(file, 1u << 20, 0, SIZE_MAX);
    check(once.size() == kSamples * 2, "length is the fact chunk's");
    check(rms(once) > 100, "music is audible");

    const Pcm twice = play(file, 1u << 20, 1, SIZE_MAX);
    check(twice.size() == (2 * kSamples - kLoopStart) * 2, "one repeat adds the loop once");
    check(std::equal(once.begin(), once.end(), twice.begin()), "first pass is the plain one");
    int worst = 0;
    for (std::size_t i = 0; i < 2 * (kSamples - kLoopStart); ++i)
        worst = std::max(worst, std::abs(twice[2 * kSamples + i] - once[2 * kLoopStart + i]));
    check(worst <= 1, "second pass repeats the loop");

    const Pcm streamed = play(file, 0x8000, -1, 2 * kSamples);
    check(std::equal(streamed.begin(), streamed.begin() + static_cast<std::ptrdiff_t>(std::min(streamed.size(), twice.size())), twice.begin()),
          "streaming through a small buffer changes nothing");
}

}  // namespace

int main() {
    engine_voice();
    music();
    std::printf("ok\n");
}
