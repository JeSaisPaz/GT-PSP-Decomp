// Recorded GE sessions: guest RAM and VRAM at a frame boundary, then every engine call of the following
// frames with the guest pages that changed before it. Replaying needs no game (tools/ge/bench.cpp) and
// draws what the game drew: each frame stores the VRAM hash it ended with. MIT licensed, own code.
#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <stdexcept>
#include <string>
#include <vector>

#include "ge/engine.hpp"

namespace gt::ge {

enum class RecordOp : uint32_t { Enqueue, ListSync, DrawSync, Run, Vblank };

struct RecordEvent {
    RecordOp op;
    uint32_t args[5];  // Vblank: displayed framebuffer address, stride, format, then the VRAM hash (low, high)
    int32_t result;
    uint32_t pages;  // changed pages stored after this record: index (RAM pages, then VRAM pages), bytes
};

struct RecordHeader {
    char magic[8];
    uint32_t ram_size, vram_size;
    uint32_t context[512];  // GeEngine::save_context
};

inline constexpr char kRecordMagic[8] = {'G', 'T', 'G', 'E', 'R', 'E', 'C', '1'};
inline constexpr uint32_t kRecordPage = 4096;

inline uint64_t hash_vram(const GuestView& g) {
    uint64_t h = 0xCBF29CE484222325ull;
    for (uint32_t i = 0; i < g.vram_size; i += 8) {
        uint64_t v;
        std::memcpy(&v, g.vram + i, 8);
        h = (h ^ v) * 0x9E3779B97F4A7C15ull;
        h ^= h >> 32;
    }
    return h;
}

inline uint8_t* record_page(const GuestView& g, uint32_t index) {
    const uint32_t ram_pages = g.ram_size / kRecordPage;
    return index < ram_pages ? g.ram + static_cast<size_t>(index) * kRecordPage
                             : g.vram + static_cast<size_t>(index - ram_pages) * kRecordPage;
}

// Call before() ahead of an engine call and after() once it returned; the engine must be idle at construction.
class GeRecorder {
public:
    GeRecorder(const GuestView& guest, const GeEngine& engine, const std::string& path, uint32_t frames)
        : guest_(guest), file_(std::fopen(path.c_str(), "wb")), frames_(frames),
          seen_(static_cast<size_t>(guest.ram_size) + guest.vram_size) {
        if (!file_) throw std::runtime_error("cannot write " + path);
        RecordHeader h{};
        std::memcpy(h.magic, kRecordMagic, sizeof h.magic);
        h.ram_size = guest.ram_size;
        h.vram_size = guest.vram_size;
        engine.save_context(h.context);
        put(&h, sizeof h);
        put(guest.ram, guest.ram_size);
        put(guest.vram, guest.vram_size);
        changed_pages();
    }
    GeRecorder(const GeRecorder&) = delete;
    GeRecorder& operator=(const GeRecorder&) = delete;
    ~GeRecorder() { std::fclose(file_); }

    void before() { pages_ = changed_pages(); }

    // False once the last frame is written.
    bool after(RecordOp op, std::initializer_list<uint32_t> args, int result = 0) {
        RecordEvent e{op, {}, result, static_cast<uint32_t>(pages_.size())};
        std::copy(args.begin(), args.end(), e.args);
        if (op == RecordOp::Vblank) {
            const uint64_t h = hash_vram(guest_);
            e.args[3] = static_cast<uint32_t>(h);
            e.args[4] = static_cast<uint32_t>(h >> 32);
            --frames_;
        }
        put(&e, sizeof e);
        put(page_bytes_.data(), page_bytes_.size());
        changed_pages();  // what the engine wrote is not guest input
        return frames_ != 0;
    }

private:
    // Pages that differ from the last look; their contents go to page_bytes_.
    std::vector<uint32_t> changed_pages() {
        std::vector<uint32_t> out;
        page_bytes_.clear();
        for (uint32_t i = 0; i < seen_.size() / kRecordPage; ++i) {
            const uint8_t* now = record_page(guest_, i);
            uint8_t* old = seen_.data() + static_cast<size_t>(i) * kRecordPage;
            if (std::memcmp(now, old, kRecordPage) == 0) continue;
            std::memcpy(old, now, kRecordPage);
            out.push_back(i);
            const auto* index = reinterpret_cast<const uint8_t*>(&i);
            page_bytes_.insert(page_bytes_.end(), index, index + 4);
            page_bytes_.insert(page_bytes_.end(), now, now + kRecordPage);
        }
        return out;
    }
    void put(const void* p, size_t n) {
        if (n != 0 && std::fwrite(p, 1, n, file_) != n) throw std::runtime_error("GE recording: write failed");
    }

    GuestView guest_;
    std::FILE* file_;
    uint32_t frames_;
    std::vector<uint8_t> seen_, page_bytes_;
    std::vector<uint32_t> pages_;
};

} // namespace gt::ge
