// Standalone H.264/AVC decoder test for the sceMpeg HLE (MIT).
//
// Decodes the opening PSMF movie's MPEG-PS stream through
// runtime/hle/avc_decode.{hpp,cpp} the same way the runtime will feed it
// (2048-byte packets / 32-packet ringbuffer chunks), checks output layout,
// reports per-frame timing, and can dump selected frames as PPM for the
// Python PSNR check against a reference screenshot (a game picture, not published).
#include "hle/avc_decode.hpp"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

namespace {

uint32_t read_be32(const uint8_t *p) {
    return (static_cast<uint32_t>(p[0]) << 24u) | (static_cast<uint32_t>(p[1]) << 16u) |
           (static_cast<uint32_t>(p[2]) << 8u) | static_cast<uint32_t>(p[3]);
}

bool load_file(const std::string &path, std::vector<uint8_t> &out) {
    std::FILE *f = std::fopen(path.c_str(), "rb");
    if (f == nullptr) return false;
    std::fseek(f, 0, SEEK_END);
    const long size = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    if (size < 0) {
        std::fclose(f);
        return false;
    }
    out.resize(static_cast<std::size_t>(size));
    const bool ok = size == 0 || std::fread(out.data(), 1, out.size(), f) == out.size();
    std::fclose(f);
    return ok;
}

bool write_ppm(const std::string &path, const GtAvcFrame &frame) {
    std::FILE *f = std::fopen(path.c_str(), "wb");
    if (f == nullptr) return false;
    std::fprintf(f, "P6\n%u %u\n255\n", frame.width, frame.height);
    std::vector<uint8_t> row(static_cast<std::size_t>(frame.width) * 3u);
    for (uint32_t y = 0; y < frame.height; ++y) {
        const uint8_t *src = frame.data + static_cast<std::size_t>(y) * frame.stride_bytes;
        for (uint32_t x = 0; x < frame.width; ++x) {
            row[x * 3u + 0u] = src[x * 4u + 0u];
            row[x * 3u + 1u] = src[x * 4u + 1u];
            row[x * 3u + 2u] = src[x * 4u + 2u];
        }
        if (std::fwrite(row.data(), 1, row.size(), f) != row.size()) {
            std::fclose(f);
            return false;
        }
    }
    std::fclose(f);
    return true;
}

std::string default_psmf() {
    if (const char *env = std::getenv("GT_AVC_PSMF"); env != nullptr && *env != '\0') return env;
#ifdef GT_REPO_ROOT
    return std::string(GT_REPO_ROOT) + "/extracted/vol/movie/gt5m/opening_us.pmf";
#else
    return "extracted/vol/movie/gt5m/opening_us.pmf";
#endif
}

}  // namespace

int main(int argc, char **argv) {
    std::string psmf_path = default_psmf();
    std::string dump_dir;
    std::vector<uint32_t> dump_frames;
    uint32_t max_frames = 0;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--psmf" && i + 1 < argc) {
            psmf_path = argv[++i];
        } else if (arg == "--dump-dir" && i + 1 < argc) {
            dump_dir = argv[++i];
        } else if (arg == "--dump-frame" && i + 1 < argc) {
            dump_frames.push_back(static_cast<uint32_t>(std::strtoul(argv[++i], nullptr, 10)));
        } else if (arg == "--max-frames" && i + 1 < argc) {
            max_frames = static_cast<uint32_t>(std::strtoul(argv[++i], nullptr, 10));
        } else {
            std::fprintf(stderr, "usage: %s [--psmf FILE] [--dump-dir DIR] [--dump-frame N]... "
                                 "[--max-frames N]\n", argv[0]);
            return 2;
        }
    }

    std::vector<uint8_t> psmf;
    if (!load_file(psmf_path, psmf)) {
        std::fprintf(stderr, "SKIP: PSMF not found: %s\n", psmf_path.c_str());
        return 77;
    }
    if (psmf.size() < 0x800u || std::memcmp(psmf.data(), "PSMF", 4) != 0) {
        std::fprintf(stderr, "bad PSMF header: %s\n", psmf_path.c_str());
        return 1;
    }
    const uint32_t stream_offset = read_be32(psmf.data() + 8);
    const uint32_t stream_size = read_be32(psmf.data() + 12);
    if (stream_offset == 0u || (stream_offset & 2047u) != 0u ||
        static_cast<uint64_t>(stream_offset) + stream_size > psmf.size()) {
        std::fprintf(stderr, "bad PSMF stream range: offset=0x%x size=0x%x file=0x%zx\n",
                     stream_offset, stream_size, psmf.size());
        return 1;
    }

    if (!dump_dir.empty()) std::filesystem::create_directories(dump_dir);

    GtAvcConfig cfg{};
    cfg.width = 480;
    cfg.height = 272;
    cfg.frame_width = 512;
    cfg.pixel_mode = 3;
    GtAvcDecoder *dec = gt_avc_create(&cfg);
    if (dec == nullptr) {
        std::fprintf(stderr, "gt_avc_create failed\n");
        return 1;
    }

    const uint8_t *stream = psmf.data() + stream_offset;
    uint64_t fed = 0;
    auto feed_chunk = [&]() -> bool {
        const uint64_t remaining = stream_size - fed;
        if (remaining == 0u) return false;
        // Same 32-packet (65536-byte) chunk size as the PSMF ringbuffer callback.
        uint64_t chunk = std::min<uint64_t>(remaining, 32u * 2048u);
        chunk &= ~uint64_t(2047u);
        if (chunk == 0u) chunk = remaining;
        if (gt_avc_feed(dec, stream + fed, static_cast<std::size_t>(chunk)) != 0) return false;
        fed += chunk;
        return true;
    };

    // Prime the decoder with the first ring chunk.
    feed_chunk();

    uint64_t frames = 0;
    std::vector<double> frame_ms;
    int64_t first_pts = 0;
    int64_t prev_pts = 0;
    uint64_t last_consumed = 0;
    bool eos = false;
    bool ok = true;
    double total_decode_ms = 0.0;

    while (!eos) {
        // Keep roughly one ringbuffer (2 MiB) ahead of the decoder.
        while (fed - gt_avc_consumed_bytes(dec) < 1024u * 2048u && fed < stream_size) {
            if (!feed_chunk()) {
                ok = false;
                break;
            }
        }
        if (!ok) break;
        if (fed >= stream_size && !gt_avc_finished(dec)) {
            // Signal EOS once all stream bytes have been fed; decode() returns
            // remaining frames first and then -1.
            gt_avc_flush(dec);
        }
        GtAvcFrame frame{};
        const auto t0 = std::chrono::steady_clock::now();
        const int r = gt_avc_decode(dec, &frame);
        const auto t1 = std::chrono::steady_clock::now();
        const double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        if (r == 1) {
            total_decode_ms += ms;
            frame_ms.push_back(ms);
            if (frame.width != 480u || frame.height != 272u || frame.stride_bytes != 512u * 4u ||
                frame.data == nullptr) {
                std::fprintf(stderr, "frame %llu bad layout %ux%u stride=%u\n",
                             static_cast<unsigned long long>(frames), frame.width, frame.height,
                             frame.stride_bytes);
                ok = false;
                break;
            }
            // Alpha must be zero and the stride gap untouched in the first frame.
            if (frames == 0) {
                for (uint32_t y = 0; y < frame.height && ok; ++y) {
                    const uint8_t *row = frame.data + static_cast<std::size_t>(y) * frame.stride_bytes;
                    for (uint32_t x = 0; x < frame.width; ++x) {
                        if (row[x * 4u + 3u] != 0u) {
                            std::fprintf(stderr, "alpha not zero at frame 0 (%u,%u)\n", x, y);
                            ok = false;
                            break;
                        }
                    }
                }
            }
            for (uint32_t want : dump_frames) {
                if (want == frames && !dump_dir.empty()) {
                    char name[64];
                    std::snprintf(name, sizeof(name), "/frame_%04u.ppm", want);
                    const std::string path = dump_dir + name;
                    if (!write_ppm(path, frame)) {
                        std::fprintf(stderr, "cannot write %s\n", path.c_str());
                        ok = false;
                    }
                }
            }
            if (frames == 0) first_pts = frame.pts;
            if (frames != 0 && frame.pts < prev_pts) {
                std::fprintf(stderr, "non-monotonic pts at frame %llu: %lld < %lld\n",
                             static_cast<unsigned long long>(frames),
                             static_cast<long long>(frame.pts),
                             static_cast<long long>(prev_pts));
                ok = false;
            }
            prev_pts = frame.pts;
            ++frames;
            last_consumed = gt_avc_consumed_bytes(dec);
            if (max_frames != 0u && frames >= max_frames) break;
        } else if (r == 0) {
            if (fed >= stream_size) {
                // Nothing left to feed and decoder wants more after flush: stop.
                std::fprintf(stderr, "decode stalled at frame %llu\n",
                             static_cast<unsigned long long>(frames));
                ok = false;
                break;
            }
        } else if (r == -1) {
            eos = true;
        } else {
            std::fprintf(stderr, "fatal decode error at frame %llu: %s\n",
                         static_cast<unsigned long long>(frames), gt_avc_error_string(dec));
            ok = false;
            break;
        }
    }

    const uint64_t consumed = gt_avc_consumed_bytes(dec);
    gt_avc_destroy(dec);

    double avg = 0.0, p50 = 0.0, p99 = 0.0, max_ms = 0.0;
    if (!frame_ms.empty()) {
        std::vector<double> sorted = frame_ms;
        std::sort(sorted.begin(), sorted.end());
        p50 = sorted[sorted.size() / 2u];
        p99 = sorted[(sorted.size() * 99u) / 100u];
        max_ms = sorted.back();
        avg = total_decode_ms / static_cast<double>(frame_ms.size());
    }
    std::printf("frames=%llu eos=%d consumed=%llu/%u first_pts=%lld last_pts=%lld timing: "
                "total=%.1f ms avg=%.3f ms p50=%.3f ms p99=%.3f ms max=%.3f ms\n",
                static_cast<unsigned long long>(frames), eos ? 1 : 0,
                static_cast<unsigned long long>(consumed), stream_size,
                static_cast<long long>(first_pts), static_cast<long long>(prev_pts),
                total_decode_ms, avg, p50, p99, max_ms);

    if (max_frames == 0u) {
        if (!eos) {
            std::fprintf(stderr, "stream did not reach EOS\n");
            ok = false;
        }
        if (consumed != stream_size) {
            std::fprintf(stderr, "consumed=%llu != stream_size=%u\n",
                         static_cast<unsigned long long>(consumed), stream_size);
            ok = false;
        }
        if (stream_size == 0x21e3000u && frames != 3866u) {
            std::fprintf(stderr, "expected 3866 frames for opening_us.pmf, got %llu\n",
                         static_cast<unsigned long long>(frames));
            ok = false;
        }
    }
    (void)last_consumed;
    return ok ? 0 : 1;
}
