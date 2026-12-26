// Plays GE recordings (ge/recording.hpp) through the GPU backend and the exact renderer:
//   gpu_compare [--scale N] [--anisotropy N] [--upscale-textures N] [--effects fsgbv] [--frames N] [--out DIR] [--time] RECORDING...
// For each frame: share of pixels that differ and by how much; DIR gets NAME.F.{exact,gpu,diff}.png of the last
// one (difference times 8). --time: only the GPU backend, with those options: several
// rounds, milliseconds per frame, and with --out the last frame. --between: tests the pictures between game frames;
// --cuts: finds bad ones in a long recording, at camera cuts above all. --sequence K: the pictures a display of
// K times 60 gets, DIR gets NAME.FRAME.I.png up to frame --frames.
#include "ge/recording.hpp"
#include "ge/softraster/softraster.hpp"
#include "platform/gpu_ge.hpp"
#include "tools/ge/softraster.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <map>

using namespace gt::ge;

namespace {

// Guest memory and an engine that follow the recording.
struct Player {
    std::vector<uint8_t> ram, vram;
    gt::GuestView guest;
    GeEngine engine;
    std::map<int, int> ids;

    explicit Player(const RecordHeader& h)
        : ram(h.ram_size), vram(h.vram_size), guest{ram.data(), h.ram_size, vram.data(), h.vram_size}, engine(guest) {}
    void start(const RecordHeader& h, const uint8_t* memory) {
        std::copy_n(memory, ram.size(), ram.data());
        std::copy_n(memory + ram.size(), vram.size(), vram.data());
        engine.restore_context(h.context);
    }
    void copy(const RecordEvent& e, const uint8_t* pages) {
        for (uint32_t i = 0; i < e.pages; ++i, pages += 4 + kRecordPage) {
            uint32_t index;
            std::memcpy(&index, pages, 4);
            std::memcpy(record_page(guest, index), pages + 4, kRecordPage);
        }
    }
    void run(const RecordEvent& e) {
        const auto& a = e.args;
        switch (e.op) {
        case RecordOp::Enqueue: ids[e.result] = engine.enqueue(a[0], a[1], static_cast<int>(a[2]), a[3], a[4] != 0); break;
        case RecordOp::ListSync: engine.list_sync(ids[static_cast<int>(a[0])], static_cast<int>(a[1])); break;
        case RecordOp::DrawSync: engine.draw_sync(static_cast<int>(a[0])); break;
        case RecordOp::Run: engine.run(); break;
        case RecordOp::Vblank: engine.next_frame(); engine.flush(); break;
        }
    }
};

struct Recording {
    std::vector<uint8_t> bytes;
    explicit Recording(const char* path) {
        std::ifstream f(path, std::ios::binary);
        bytes.assign(std::istreambuf_iterator<char>(f), {});
        if (bytes.size() < sizeof(RecordHeader) || std::memcmp(bytes.data(), kRecordMagic, 8) != 0)
            throw std::runtime_error(std::string("not a GE recording: ") + path);
    }
    const RecordHeader& header() const { return *reinterpret_cast<const RecordHeader*>(bytes.data()); }
    const uint8_t* memory() const { return bytes.data() + sizeof(RecordHeader); }
    // Calls f(event, its pages) for each event until it returns false.
    template <class F>
    void events(F f) const {
        const uint8_t* p = memory() + header().ram_size + header().vram_size;
        const uint8_t* const end = bytes.data() + bytes.size();
        while (p + sizeof(RecordEvent) <= end) {
            RecordEvent e;
            std::memcpy(&e, p, sizeof e);
            p += sizeof e;
            if (!f(e, p)) return;
            p += size_t{e.pages} * (4 + kRecordPage);
        }
    }
};

// Of the letters: f FXAA, s SMAA, g colour grade, b bloom, v vignette.
gt::platform::GpuGe::Effects effects_of(const std::string& letters) {
    const auto has = [&](char c) { return letters.find(c) != std::string::npos; };
    using Aa = gt::platform::GpuGe::Antialiasing;
    return {has('s') ? Aa::Smaa : has('f') ? Aa::Fxaa : Aa::Off, has('g'), has('b'), has('v')};
}

void measure(const Recording& r, const std::string& name, const gt::platform::GpuGe::Options& options, const std::string& label, const std::string& out) {
    const uint32_t scale = options.scale;
    Player p(r.header());
    gt::platform::GpuGe gpu(p.guest, nullptr, options);
    p.engine.set_backend(&gpu);
    std::printf("%s, %ux%u, %s\n", name.c_str(), 480 * scale, 272 * scale, gpu.device_name());
    uint32_t shown = 0;
    PixelFormat shown_format{};
    for (int round = 0; round < 4; ++round) {
        p.start(r.header(), r.memory());
        double ms = 0, walk = 0;
        int frames = 0;
        gt::platform::GpuGeStats s;
        r.events([&](const RecordEvent& e, const uint8_t* pages) {
            p.copy(e, pages);
            const auto from = std::chrono::steady_clock::now();
            p.run(e);
            const auto walked = std::chrono::steady_clock::now();
            walk += std::chrono::duration<double, std::milli>(walked - from).count();
            if (e.op == RecordOp::Vblank) {
                s = gpu.stats();
                shown = e.args[0];
                shown_format = static_cast<PixelFormat>(e.args[2]);
                gpu.present(e.args[0], e.args[1], static_cast<PixelFormat>(e.args[2]));
                ++frames;
            }
            ms += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count();
            return true;
        });
        std::printf("  round %d: %.2f ms per frame (%.2f walking the lists); last frame %u draws in %u batches, %u triangles, %u textures\n", round,
                    ms / frames, walk / frames, s.draws, s.batches, s.triangles, s.uploads);
    }
    // The last frame drawn again on its own, waiting for the GPU each time: the difference between two sets of effects
    // is their cost.
    gt::platform::GpuGe::Between b;
    std::vector<double> again;
    for (int i = 0; i < 200; ++i) {
        const auto from = std::chrono::steady_clock::now();
        if (gpu.read_between(1.0f, b).empty()) break;
        again.push_back(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count());
    }
    std::sort(again.begin(), again.end());
    if (!again.empty()) std::printf("  drawn again: median %.2f ms, best %.2f ms with reading it back\n", again[again.size() / 2], again[0]);
    if (!out.empty()) {
        uint32_t w = 0, h = 0;
        const std::vector<uint32_t> px = gpu.read_framebuffer(shown, shown_format, w, h);
        write_png_rgb(out + "/" + name + ".x" + std::to_string(scale) + ".a" + std::to_string(options.anisotropy) + ".u" + std::to_string(options.upscale_textures) + label + ".png", px.data(), w, h);
    }
    p.engine.set_backend(nullptr);
}

void compare(const Recording& r, const std::string& name, int last, const std::string& out) {
    Player exact(r.header()), other(r.header());
    SoftRaster soft(exact.guest);
    gt::platform::GpuGe gpu(other.guest, nullptr, {});
    exact.engine.set_backend(&soft);
    other.engine.set_backend(&gpu);
    exact.start(r.header(), r.memory());
    other.start(r.header(), r.memory());
    int frame = 0;
    r.events([&](const RecordEvent& e, const uint8_t* pages) {
        for (Player* p : {&exact, &other}) {
            p->copy(e, pages);
            p->run(e);
        }
        if (e.op != RecordOp::Vblank) return true;
        ++frame;
        soft.present(e.args[0], e.args[1], static_cast<PixelFormat>(e.args[2]));
        uint32_t w = 0, h = 0;
        const uint32_t* want = soft.present_pixels(&w, &h);
        const std::vector<uint32_t> got = gpu.read_framebuffer(e.args[0], static_cast<PixelFormat>(e.args[2]), w, h);
        std::vector<uint32_t> diff(got.size());
        size_t any = 0, visible = 0, wrong = 0;
        for (size_t i = 0; i < got.size(); ++i) {
            int worst = 0;
            for (int c = 0; c < 24; c += 8) {
                const int d = std::abs(static_cast<int>(got[i] >> c & 255u) - static_cast<int>(want[i] >> c & 255u));
                worst = std::max(worst, d);
                diff[i] |= static_cast<uint32_t>(std::min(d * 8, 255)) << c;
            }
            any += worst != 0;
            visible += worst > 16;
            wrong += worst > 48;
        }
        const double all = static_cast<double>(got.size()) / 100.0;
        std::printf("%s frame %d: %.2f%% of pixels differ, %.2f%% by more than 16, %.2f%% by more than 48\n", name.c_str(), frame,
                    static_cast<double>(any) / all, static_cast<double>(visible) / all, static_cast<double>(wrong) / all);
        if (frame != last) return true;
        const std::string base = out + "/" + name + "." + std::to_string(frame);
        write_png_rgb(base + ".exact.png", want, w, h);
        write_png_rgb(base + ".gpu.png", got.data(), w, h);
        write_png_rgb(base + ".diff.png", diff.data(), w, h);
        return false;
    });
    exact.engine.set_backend(nullptr);
    other.engine.set_backend(nullptr);
}

// Leaves out every second frame, draws it from its neighbours and compares it with the real one; for comparison,
// the same for the frame before, which is what the screen shows without pictures in between.
void compare_between(const Recording& r, const std::string& name, uint32_t scale, const gt::platform::GpuGe::Effects& effects, const std::string& out) {
    Player all(r.header()), half(r.header());
    gt::platform::GpuGe truth(all.guest, nullptr, {.scale = scale, .effects = effects}), gpu(half.guest, nullptr, {.scale = scale, .effects = effects});
    all.engine.set_backend(&truth);
    half.engine.set_backend(&gpu);
    all.start(r.header(), r.memory());
    half.start(r.header(), r.memory());
    std::vector<uint32_t> one_ago, two_ago;  // drawn frames of `all`
    int frame = 0, steady = 0;  // steady: vblanks since the game last missed one; a miss moves the middle elsewhere
    const auto wrong = [](const std::vector<uint32_t>& a, const std::vector<uint32_t>& b) {
        size_t n = 0;
        for (size_t i = 0; i < a.size(); ++i)
            for (int c = 0; c < 24; c += 8)
                if (std::abs(static_cast<int>(a[i] >> c & 255u) - static_cast<int>(b[i] >> c & 255u)) > 48) {
                    ++n;
                    break;
                }
        return 100.0 * static_cast<double>(n) / static_cast<double>(a.size());
    };
    r.events([&](const RecordEvent& e, const uint8_t* pages) {
        for (Player* p : {&all, &half}) {
            p->copy(e, pages);
            p->run(e);
        }
        if (e.op != RecordOp::Vblank) return true;
        const PixelFormat format = static_cast<PixelFormat>(e.args[2]);
        steady = truth.stats().batches != 0 ? steady + 1 : 0;
        truth.present(e.args[0], e.args[1], format);
        gpu.present(e.args[0], e.args[1], format);
        ++frame;
        half.engine.set_drawing(frame % 2 == 0);  // `half` draws the odd frames only
        gt::platform::GpuGe::Between b;
        const std::vector<uint32_t> drawn = truth.read_between(1.0f, b);  // the frame itself, drawn again
        if (frame % 2 == 1 && steady >= 5) {
            const std::vector<uint32_t> middle = gpu.read_between(0.5f, b);
            std::printf("%s frame %d: ", name.c_str(), frame - 1);
            if (middle.empty() || one_ago.empty() || two_ago.empty()) std::printf("cannot be drawn between");
            else std::printf("%.2f%% clearly wrong between, %.2f%% with the frame before", wrong(middle, one_ago), wrong(two_ago, one_ago));
            std::printf("; whole %d cut %d, %u of %u batches matched, camera %.4f rad %.3f\n", b.whole, b.cut, b.matched, b.batches,
                        static_cast<double>(b.angle), static_cast<double>(b.distance));
            if (!out.empty() && !middle.empty() && !one_ago.empty() && !two_ago.empty()) {
                const std::string base = out + "/" + name + "." + std::to_string(frame - 1);
                write_png_rgb(base + ".between.png", middle.data(), 480 * scale, 272 * scale);
                write_png_rgb(base + ".real.png", one_ago.data(), 480 * scale, 272 * scale);
                write_png_rgb(base + ".before.png", two_ago.data(), 480 * scale, 272 * scale);
            }
        }
        two_ago = std::move(one_ago);
        one_ago = drawn;
        return true;
    });
    all.engine.set_backend(nullptr);
    half.engine.set_backend(nullptr);
}

// The pictures a display of k times 60 is shown, in order: for each game frame up to `last` the way there from the
// frame before (t = 1/k ... 1). NAME.FRAME.I.png, I from 1 to k.
void sequence(const Recording& r, const std::string& name, uint32_t k, int last, uint32_t scale, const std::string& out) {
    Player p(r.header());
    gt::platform::GpuGe gpu(p.guest, nullptr, {.scale = scale});
    p.engine.set_backend(&gpu);
    p.start(r.header(), r.memory());
    int frame = 0;
    r.events([&](const RecordEvent& e, const uint8_t* pages) {
        p.copy(e, pages);
        p.run(e);
        if (e.op != RecordOp::Vblank) return true;
        gpu.present(e.args[0], e.args[1], static_cast<PixelFormat>(e.args[2]));
        ++frame;
        gt::platform::GpuGe::Between b;
        for (uint32_t i = 1; i <= k; ++i) {
            const std::vector<uint32_t> px = gpu.read_between(static_cast<float>(i) / static_cast<float>(k), b);
            if (px.empty()) break;
            write_png_rgb(out + "/" + name + "." + std::to_string(frame) + "." + std::to_string(i) + ".png", px.data(), 480 * scale, 272 * scale);
        }
        std::printf("%s frame %d: cut %d, %u of %u batches matched\n", name.c_str(), frame, b.cut, b.matched, b.batches);
        return frame < last;
    });
    p.engine.set_backend(nullptr);
}

// Draws the picture in the middle of every two game frames and finds the bad ones: far from both, though both are
// drawn from the same things. A cut is fine when it is noticed.
void check_cuts(const Recording& r, const std::string& name, const std::string& out) {
    Player p(r.header());
    gt::platform::GpuGe gpu(p.guest, nullptr, {});
    p.engine.set_backend(&gpu);
    p.start(r.header(), r.memory());
    std::vector<uint32_t> last;
    int frame = 0, cuts = 0, bad = 0, drawn = 0;
    const auto wrong = [](const std::vector<uint32_t>& a, const std::vector<uint32_t>& b) {
        size_t n = 0;
        for (size_t i = 0; i < a.size(); ++i)
            for (int c = 0; c < 24; c += 8)
                if (std::abs(static_cast<int>(a[i] >> c & 255u) - static_cast<int>(b[i] >> c & 255u)) > 48) {
                    ++n;
                    break;
                }
        return 100.0 * static_cast<double>(n) / static_cast<double>(a.size());
    };
    r.events([&](const RecordEvent& e, const uint8_t* pages) {
        p.copy(e, pages);
        p.run(e);
        if (e.op != RecordOp::Vblank) return true;
        gpu.present(e.args[0], e.args[1], static_cast<PixelFormat>(e.args[2]));
        ++frame;
        uint32_t w = 0, h = 0;
        gt::platform::GpuGe::Between b;
        const std::vector<uint32_t> middle = gpu.read_between(0.5f, b);
        const std::vector<uint32_t> now = gpu.read_framebuffer(gpu.last_target(), static_cast<PixelFormat>(e.args[2]), w, h);
        const double jump = last.empty() ? 0.0 : wrong(last, now);
        if (b.cut) {
            ++cuts;
            std::printf("%s frame %d: cut (%.0f%% of the picture changes, %u of %u batches matched, %.3f rad %.2f m)\n", name.c_str(), frame, jump,
                        b.matched, b.batches, static_cast<double>(b.angle), static_cast<double>(b.distance));
        } else if (!middle.empty() && jump > 15.0) {
            ++drawn;
            const double off = std::min(wrong(middle, last), wrong(middle, now));
            if (off > 0.8 * jump) {
                ++bad;
                std::printf("%s frame %d: BAD: %.0f%% off from both, they differ by %.0f%%; %u of %u batches matched, %.3f rad %.2f m\n", name.c_str(),
                            frame, off, jump, b.matched, b.batches, static_cast<double>(b.angle), static_cast<double>(b.distance));
                if (!out.empty()) {
                    const std::string base = out + "/" + name + "." + std::to_string(frame);
                    write_png_rgb(base + ".1last.png", last.data(), w, h);
                    write_png_rgb(base + ".2middle.png", middle.data(), w, h);
                    write_png_rgb(base + ".3now.png", now.data(), w, h);
                }
            }
        }
        last = now;
        return true;
    });
    std::printf("%s: %d frames, %d cuts, %d with much motion, %d of them bad\n", name.c_str(), frame, cuts, drawn, bad);
    p.engine.set_backend(nullptr);
}

} // namespace

int main(int argc, char** argv) try {
    uint32_t scale = 1, anisotropy = 1, upscale = 0;
    gt::platform::GpuGe::Effects effects;
    int frames = 3;
    uint32_t between_k = 0;
    bool time = false, between = false, cuts = false;
    std::string out, letters;
    std::vector<const char*> files;
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        if (a == "--scale" && i + 1 < argc) scale = static_cast<uint32_t>(std::atoi(argv[++i]));
        else if (a == "--anisotropy" && i + 1 < argc) anisotropy = static_cast<uint32_t>(std::atoi(argv[++i]));
        else if (a == "--upscale-textures" && i + 1 < argc) upscale = static_cast<uint32_t>(std::atoi(argv[++i]));
        else if (a == "--frames" && i + 1 < argc) frames = std::atoi(argv[++i]);
        else if (a == "--out" && i + 1 < argc) out = argv[++i];
        else if (a == "--effects" && i + 1 < argc) effects = effects_of(letters = argv[++i]);
        else if (a == "--time") time = true;
        else if (a == "--between") between = true;
        else if (a == "--cuts") cuts = true;
        else if (a == "--sequence" && i + 1 < argc) between_k = static_cast<uint32_t>(std::atoi(argv[++i]));
        else files.push_back(argv[i]);
    }
    std::setvbuf(stdout, nullptr, _IOLBF, 1 << 16);
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen");
    for (const char* path : files) {
        const Recording r(path);
        std::string name = path;
        name = name.substr(name.rfind('/') + 1);
        if (between_k != 0) sequence(r, name, between_k, frames, scale, out.empty() ? "." : out);
        else if (cuts) check_cuts(r, name, out);
        else if (between) compare_between(r, name, scale, effects, out);
        else if (time) measure(r, name, {.scale = scale, .anisotropy = anisotropy, .upscale_textures = upscale, .effects = effects}, letters.empty() ? "" : "." + letters, out);
        else compare(r, name, frames, out.empty() ? "." : out);
    }
    return files.empty() ? 2 : 0;
} catch (const std::exception& e) {
    std::fprintf(stderr, "gpu_compare: %s\n", e.what());
    return 1;
}
