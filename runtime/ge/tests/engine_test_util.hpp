// GE test harness: fake guest memory and a recording backend (MIT).
#pragma once

#include <bit>
#include <cstdio>
#include <cstring>
#include <vector>

#include "ge/engine.hpp"

static int g_failures = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)
#define CHECK_NEAR(a, b) CHECK(std::fabs((a) - (b)) < 1e-4f)

namespace gtest {

struct Guest {
    std::vector<uint8_t> ram = std::vector<uint8_t>(4u << 20);
    std::vector<uint8_t> vram = std::vector<uint8_t>(2u << 20);
    gt::GuestView view{ram.data(), static_cast<uint32_t>(ram.size()), vram.data(),
                       static_cast<uint32_t>(vram.size())};
    void w32(uint32_t addr, uint32_t v) { std::memcpy(view.ptr(addr, 4), &v, 4); }
    void w16(uint32_t addr, uint16_t v) { std::memcpy(view.ptr(addr, 2), &v, 2); }
    void w8(uint32_t addr, uint8_t v) { *view.ptr(addr, 1) = v; }
    void wf(uint32_t addr, float f) { w32(addr, std::bit_cast<uint32_t>(f)); }
    // Writes command words from `addr`; returns the address after the last.
    uint32_t list(uint32_t addr, std::initializer_list<uint32_t> words) {
        for (uint32_t w : words) { w32(addr, w); addr += 4; }
        return addr;
    }
};

inline constexpr uint32_t op(uint32_t cmd, uint32_t data = 0) { return (cmd << 24) | (data & 0xFFFFFFu); }
inline uint32_t f24(float f) { return std::bit_cast<uint32_t>(f) >> 8; }

struct Recorder : gt::ge::GeBackend {
    struct Draw { gt::ge::Primitive prim; std::vector<gt::ge::Vertex> v; gt::ge::GeState state; };
    std::vector<Draw> draws;
    std::vector<std::pair<gt::ge::ClearDesc, gt::ge::GeState>> clears;
    std::vector<gt::ge::CopyDesc> copies;
    gt::ge::GeState state;
    int begins = 0, ends = 0, states = 0, uploads = 0;
    uint32_t fb = 0;
    void begin_frame(uint32_t a, uint32_t, gt::ge::PixelFormat) override { ++begins; fb = a; }
    void end_frame() override { ++ends; }
    void set_state(const gt::ge::GeState& s) override { state = s; ++states; }
    gt::ge::TextureHandle upload_texture(const gt::ge::TextureUpload&) override { return ++uploads; }
    void release_texture(gt::ge::TextureHandle) override {}
    void draw(gt::ge::Primitive p, const gt::ge::Vertex* v, uint32_t n) override {
        draws.push_back({p, std::vector<gt::ge::Vertex>(v, v + n), state});
    }
    void clear(const gt::ge::ClearDesc& c) override { clears.push_back({c, state}); }
    void copy(const gt::ge::CopyDesc& c) override { copies.push_back(c); }
};

// Backend that takes the engine's raw GeVertex path (draw_ge).
struct RawRecorder : Recorder {
    struct RawDraw {
        gt::ge::Primitive prim;
        std::vector<gt::ge::GeVertex> v;
        gt::ge::GeState state;
    };
    std::vector<RawDraw> raw;
    bool wants_ge_vertices() const override { return true; }
    void draw_ge(gt::ge::Primitive p, const gt::ge::GeVertex* v, uint32_t n) override {
        raw.push_back({p, std::vector<gt::ge::GeVertex>(v, v + n), state});
    }
};

} // namespace gtest
