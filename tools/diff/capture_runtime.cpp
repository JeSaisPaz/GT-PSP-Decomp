#include "capture_api.hpp"
#include "ctx_io.hpp"

#include "psprecomp/guest_memory.hpp"
#include "psprecomp/runtime.hpp"

#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace gt_diff {
namespace {

struct FnState {
    std::uint32_t count{};
    std::vector<std::uint64_t> hashes;
};

std::unordered_map<std::uint32_t, FnState> g_states;
Snapshot g_baseline;
bool g_base_ready = false;
bool g_env_ready = false;
std::string g_dir = "work/diff/ctx";
std::uint32_t g_max_ctx = 8;

void read_env() {
    if (g_env_ready) return;
    g_env_ready = true;
    if (const char* d = std::getenv("GT_DIFF_CAPTURE_DIR"); d && *d) g_dir = d;
    if (const char* m = std::getenv("GT_DIFF_MAX_CTX"); m && *m) {
        const long v = std::strtol(m, nullptr, 0);
        if (v > 0) g_max_ctx = static_cast<std::uint32_t>(v);
    }
}

std::string hex8(std::uint32_t v) {
    static const char* digits = "0123456789abcdef";
    std::string s(8, '0');
    for (int i = 7; i >= 0; --i) {
        s[static_cast<std::size_t>(i)] = digits[v & 15u];
        v >>= 4u;
    }
    return s;
}

bool ensure_baseline(psprecomp::Runtime& rt) {
    if (g_base_ready) return true;
    const auto& mem = rt.memory();
    const auto& ram = mem.bytes();
    const auto& vram = mem.vram_bytes();
    if (ram.size() != kRamSize || vram.size() != kVramSize) return false;
    if (!std::filesystem::exists(g_dir + "/_base.z")) {
        if (!save_baseline(g_dir, ram.data(), ram.size(), vram.data(), vram.size())) return false;
    }
    g_baseline.ram = ram;
    g_baseline.vram = vram;
    g_base_ready = true;
    return true;
}

void append_log(const std::string& line) {
    std::ofstream log(g_dir + "/capture.tsv", std::ios::app);
    if (log) log << line << "\n";
}

} // namespace

void capture_entry(psprecomp::Runtime& rt, const psprecomp::AllegrexContext& ctx, std::uint32_t addr) {
    read_env();
    FnState& state = g_states[addr];
    if (state.count >= g_max_ctx) return;
    if (!ensure_baseline(rt)) return;

    const auto& mem = rt.memory();
    const auto& ram = mem.bytes();
    const auto& vram = mem.vram_bytes();
    const std::uint64_t hash = hash_regs_memory(ctx, addr, ram.data(), ram.size(), vram.data(), vram.size());
    for (const std::uint64_t seen : state.hashes) {
        if (seen == hash) return;
    }

    ContextHeader header{};
    header_from_regs(ctx, addr, psprecomp::runtime_thread_uid(), psprecomp::runtime_thread_name(), header);

    std::vector<PageRef> pages;
    std::vector<std::uint8_t> page_bytes;
    for (std::uint32_t i = 0; i < kRamPages; ++i) {
        const std::size_t off = static_cast<std::size_t>(i) * kPageSize;
        if (std::memcmp(ram.data() + off, g_baseline.ram.data() + off, kPageSize) == 0) continue;
        pages.push_back(PageRef{0, i});
        page_bytes.insert(page_bytes.end(), ram.begin() + static_cast<std::ptrdiff_t>(off),
                          ram.begin() + static_cast<std::ptrdiff_t>(off + kPageSize));
    }
    for (std::uint32_t i = 0; i < kVramPages; ++i) {
        const std::size_t off = static_cast<std::size_t>(i) * kPageSize;
        if (std::memcmp(vram.data() + off, g_baseline.vram.data() + off, kPageSize) == 0) continue;
        pages.push_back(PageRef{1, i});
        page_bytes.insert(page_bytes.end(), vram.begin() + static_cast<std::ptrdiff_t>(off),
                          vram.begin() + static_cast<std::ptrdiff_t>(off + kPageSize));
    }

    const std::uint32_t seq = state.count;
    const std::string dir = g_dir + "/" + hex8(addr);
    const std::string path = dir + "/" + std::to_string(seq) + ".bin";
    if (!save_context(path, header, pages, page_bytes)) return;

    state.hashes.push_back(hash);
    state.count++;
    append_log(hex8(addr) + "\t" + std::to_string(seq) + "\t" + std::to_string(pages.size()) +
               "\t" + path);
}

} // namespace gt_diff
