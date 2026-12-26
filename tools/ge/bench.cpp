// ge_bench: replays recorded race frames (runtime/ge/recording.hpp, written by the gt_headless control
// command `gerec`) through GeEngine and the exact renderer, without the game.
//
// usage: ge_bench [--threads 1,2,4,8] [--loops N] [--frames] <recording>...
//   Prints per thread count: wall and CPU milliseconds per vblank (minimum and median over loops of the
//   per-recording mean, and the slowest frame's median). Exits 1 if a frame's VRAM differs from what the
//   recording run drew.  --frames lists every frame.
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iterator>
#include <map>
#include <memory>
#include <string>

#include "ge/recording.hpp"
#include "ge/softraster/softraster.hpp"

using namespace gt::ge;

namespace {

struct Recording {
    std::string path;
    std::vector<uint8_t> file;
    const RecordHeader& header() const { return *reinterpret_cast<const RecordHeader*>(file.data()); }
};

struct FrameTime {
    double wall, cpu;
};

double cpu_ms() {
    timespec t;
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &t);
    return static_cast<double>(t.tv_sec) * 1e3 + static_cast<double>(t.tv_nsec) * 1e-6;
}

double median(std::vector<double> v) {
    std::sort(v.begin(), v.end());
    return v[v.size() / 2];
}

// One machine per recording and thread count: the texture cache stays warm between loops, as in a race.
struct Machine {
    const Recording& rec;
    std::vector<uint8_t> ram, vram;
    gt::GuestView guest;
    GeEngine engine;
    SoftRaster soft;
    uint32_t mismatches = 0;

    Machine(const Recording& r, uint32_t threads)
        : rec(r), ram(r.header().ram_size), vram(r.header().vram_size),
          guest{ram.data(), r.header().ram_size, vram.data(), r.header().vram_size}, engine(guest), soft(guest) {
        soft.set_max_threads(threads);
        engine.set_backend(&soft);
    }

    // Plays every frame; only the engine calls are timed.
    std::vector<FrameTime> play() {
        const uint8_t* p = rec.file.data() + sizeof(RecordHeader);
        std::copy_n(p, ram.size(), ram.data());
        std::copy_n(p + ram.size(), vram.size(), vram.data());
        p += ram.size() + vram.size();
        engine.restore_context(rec.header().context);
        std::map<int, int> ids;  // recorded list id -> ours
        std::vector<FrameTime> frames;
        FrameTime t{0, 0};
        const uint8_t* end = rec.file.data() + rec.file.size();
        while (p + sizeof(RecordEvent) <= end) {
            RecordEvent e;
            std::memcpy(&e, p, sizeof e);
            p += sizeof e;
            for (uint32_t i = 0; i < e.pages; ++i, p += 4 + kRecordPage) {
                uint32_t index;
                std::memcpy(&index, p, 4);
                std::memcpy(record_page(guest, index), p + 4, kRecordPage);
            }
            const double c0 = cpu_ms();
            const auto w0 = std::chrono::steady_clock::now();
            switch (e.op) {
            case RecordOp::Enqueue:
                ids[e.result] = engine.enqueue(e.args[0], e.args[1], static_cast<int>(e.args[2]), e.args[3], e.args[4] != 0);
                break;
            case RecordOp::ListSync: engine.list_sync(ids[static_cast<int>(e.args[0])], static_cast<int>(e.args[1])); break;
            case RecordOp::DrawSync: engine.draw_sync(static_cast<int>(e.args[0])); break;
            case RecordOp::Run: engine.run(); break;
            case RecordOp::Vblank:
                engine.next_frame();
                engine.flush();
                break;
            }
            t.wall += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - w0).count();
            t.cpu += cpu_ms() - c0;
            if (e.op != RecordOp::Vblank) continue;
            const uint64_t want = e.args[3] | static_cast<uint64_t>(e.args[4]) << 32;
            if (hash_vram(guest) != want) {
                if (mismatches++ == 0)
                    std::fprintf(stderr, "%s: frame %zu differs from the recording\n", rec.path.c_str(), frames.size());
            }
            frames.push_back(t);
            t = {0, 0};
        }
        return frames;
    }
};

} // namespace

int main(int argc, char** argv) {
    std::vector<uint32_t> threads{1, 2, 4, 8};
    int loops = 5;
    bool list_frames = false;
    std::vector<Recording> recs;
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        if (a == "--threads" && i + 1 < argc) {
            threads.clear();
            for (const char* s = argv[++i]; *s;) {
                char* next;
                threads.push_back(static_cast<uint32_t>(std::strtoul(s, &next, 10)));
                s = *next ? next + 1 : next;
            }
        } else if (a == "--loops" && i + 1 < argc) {
            loops = std::max(1, std::atoi(argv[++i]));
        } else if (a == "--frames") {
            list_frames = true;
        } else {
            std::ifstream f(a, std::ios::binary);
            Recording r{a, {std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()}};
            if (r.file.size() < sizeof(RecordHeader) || std::memcmp(r.header().magic, kRecordMagic, 8) != 0) {
                std::fprintf(stderr, "ge_bench: %s is not a GE recording\n", a.c_str());
                return 2;
            }
            recs.push_back(std::move(r));
        }
    }
    if (recs.empty() || threads.empty()) {
        std::fprintf(stderr, "usage: ge_bench [--threads 1,2,4,8] [--loops N] [--frames] <recording>...\n");
        return 2;
    }
    double load = 0;
    std::ifstream("/proc/loadavg") >> load;
    std::printf("load %.1f, %d loops\n%-28s %7s %17s %17s %10s\n", load, loops, "recording", "threads",
                "wall min/med ms", "cpu min/med ms", "worst med");
    uint32_t mismatches = 0;
    for (const Recording& rec : recs) {
        std::vector<std::unique_ptr<Machine>> machines;
        for (uint32_t n : threads) {
            machines.push_back(std::make_unique<Machine>(rec, n));
            machines.back()->play();  // warm caches, not timed
        }
        // Thread counts take turns, so a change of the machine's load hits all of them.
        std::vector<std::vector<std::vector<FrameTime>>> runs(threads.size());
        for (int k = 0; k < loops; ++k)
            for (size_t m = 0; m < machines.size(); ++m) runs[m].push_back(machines[m]->play());
        for (size_t m = 0; m < machines.size(); ++m) {
            const size_t frames = runs[m][0].size();
            std::vector<double> wall, cpu, by_frame;
            for (const auto& run : runs[m]) {
                double w = 0, c = 0;
                for (const FrameTime& f : run) w += f.wall, c += f.cpu;
                wall.push_back(w / static_cast<double>(frames));
                cpu.push_back(c / static_cast<double>(frames));
            }
            for (size_t f = 0; f < frames; ++f) {
                std::vector<double> v;
                for (const auto& run : runs[m]) v.push_back(run[f].wall);
                by_frame.push_back(median(v));
                if (list_frames) std::printf("  frame %2zu threads %u: %.2f ms\n", f, threads[m], by_frame.back());
            }
            const std::string name = rec.path.substr(rec.path.rfind('/') + 1);
            std::printf("%-28s %7u %8.2f/%8.2f %8.2f/%8.2f %10.2f\n", name.c_str(), threads[m],
                        *std::min_element(wall.begin(), wall.end()), median(wall),
                        *std::min_element(cpu.begin(), cpu.end()), median(cpu),
                        *std::max_element(by_frame.begin(), by_frame.end()));
            mismatches += machines[m]->mismatches;
        }
    }
    if (mismatches) std::printf("MISMATCH: %u frames differ from the recording\n", mismatches);
    else std::printf("every frame identical to the recording\n");
    return mismatches != 0;
}
