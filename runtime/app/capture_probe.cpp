// Capture-build probe for the r9 differential harness (tools/diff): records
// real entry contexts of EBOOT functions during a recompiled-game run.
// Linked only into gt_headless_capture (GT_CAPTURE=1 tools/recomp/build_gt.sh)
// and active only when GT_DIFF_CAPTURE_DIR is set. Context directories are
// named by ELF VA (runtime VA - load base), as gt-r9 (rust/r9) expects;
// GT_DIFF_MAX_CTX caps contexts per function (tools/diff/capture_runtime.cpp).
// GT_DIFF_CAPTURE_LIST=<list> restricts contexts to listed functions (first
// token per line: ELF or runtime VA, gt-r9 list format); every context costs
// a full-RAM hash and a zlib pass (~1-4 MB each), so whole-game capture is
// too slow. GT_DIFF_CAPTURE_FROM_US=<guest us> starts capturing (and takes the
// _base.z snapshot) at that time: a context stores the pages that differ from
// its base, so a base from the middle of a race keeps race contexts small.
// Rerun into the same directory only with the same start time and
// input script. GT_DIFF_REACHED_OUT=<file> receives every EBOOT function entered
// this run (ELF VA), listed or not.
#include "capture_api.hpp"
#include "ctx_io.hpp"

#include "core/core.hpp"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace {

psprecomp::Runtime::RawHookPrologueFn g_prev = nullptr;
std::uint32_t g_lo = 0; // EBOOT image [g_lo, g_hi), runtime VA
std::uint32_t g_hi = 0;
std::string g_dir;
std::vector<std::uint32_t> g_calls; // per instruction word: entries this run
std::vector<std::uint32_t> g_calls_started; // entries since g_from_us
std::vector<std::uint8_t> g_have;   // per instruction word: contexts already on disk
std::uint64_t g_from_us = 0;
bool g_checked = false;
bool g_refused = false;

bool baseline_matches(const psprecomp::Runtime& rt) {
    if (!std::filesystem::exists(g_dir + "/_base.z")) return true;
    gt_diff::Snapshot base;
    return gt_diff::load_baseline(g_dir, base) && base.ram == rt.memory().bytes() &&
           base.vram == rt.memory().vram_bytes();
}

bool capture_prologue(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx, std::uint32_t pc) {
    if (pc >= g_lo && pc < g_hi && !g_refused) {
        const std::uint32_t elf = pc - g_lo;
        ++g_calls[elf >> 2];
        // Attempt on calls 1, 2, 4, 8, ...: bounds the full-RAM hash for hot or
        // state-identical callers while still sampling later calls.
        const bool started = g_from_us == 0u || gt::core::virtual_time_us() >= g_from_us;
        const std::uint32_t n = started ? ++g_calls_started[elf >> 2] : 0u;
        bool attempt = started && !g_have[elf >> 2] && (n & (n - 1u)) == 0u;
        if (started && !g_checked) {
            // capture_runtime keeps an existing _base.z but snapshots its diff
            // baseline from live RAM at its first call. Refuse a _base.z from
            // another boot state, and make that first call happen right now.
            g_checked = true;
            g_refused = !baseline_matches(rt);
            if (g_refused) {
                std::fprintf(stderr, "capture: %s/_base.z does not match this run's boot state (another run "
                             "or unreadable); refusing to capture, use a fresh GT_DIFF_CAPTURE_DIR\n",
                             g_dir.c_str());
                rt.stop("capture refused: " + g_dir + "/_base.z does not match this run");
            }
            attempt = !g_refused;
        }
        if (attempt) gt_diff::capture_entry(rt, ctx, elf);
    }
    return g_prev != nullptr && g_prev(rt, ctx, pc);
}

struct RunSummary {
    ~RunSummary() {
        if (g_calls.empty()) return;
        std::ofstream out;
        if (const char* p = std::getenv("GT_DIFF_REACHED_OUT"); p != nullptr && *p != '\0') out.open(p);
        std::size_t reached = 0;
        char line[16];
        for (std::size_t i = 0; i < g_calls.size(); ++i) {
            if (g_calls[i] == 0u) continue;
            ++reached;
            std::snprintf(line, sizeof line, "0x%08zx\n", i * 4u);
            if (out) out << line;
        }
        std::fprintf(stderr, "[capture] reached %zu EBOOT functions this run (%s)\n", reached, g_dir.c_str());
    }
} g_summary;

} // namespace

// Chains to `prev` (the raw prologue already installed, e.g. --adhoc-vm gtts).
// Functions whose ELF-VA directory already holds contexts (an earlier run into
// the same directory) are skipped, so sequential runs add to the corpus; only
// the boot entry function's first context is rewritten (same boot state).
extern "C" bool gt_capture_install(psprecomp::Runtime* rt, psprecomp::Runtime::RawHookPrologueFn prev,
                                   std::uint32_t image_lo, std::uint32_t image_hi) {
    const char* dir = std::getenv("GT_DIFF_CAPTURE_DIR");
    if (dir == nullptr || *dir == '\0' || image_hi <= image_lo) return false;
    g_dir = dir;
    if (const char* us = std::getenv("GT_DIFF_CAPTURE_FROM_US"); us != nullptr) g_from_us = std::strtoull(us, nullptr, 0);
    g_prev = prev;
    g_lo = image_lo;
    g_hi = image_hi;
    const std::size_t words = (image_hi - image_lo + 3u) / 4u;
    g_calls.assign(words, 0u);
    g_calls_started.assign(words, 0u);
    g_have.assign(words, 0u);
    if (const char* list = std::getenv("GT_DIFF_CAPTURE_LIST"); list != nullptr && *list != '\0') {
        std::ifstream in(list);
        if (!in) {
            std::fprintf(stderr, "capture: cannot read GT_DIFF_CAPTURE_LIST %s\n", list);
            return false;
        }
        std::vector<std::uint8_t> listed(words, 0u);
        std::string row;
        while (std::getline(in, row)) {
            std::istringstream fields(row);
            std::string tok;
            if (!(fields >> tok) || tok[0] == '#') continue;
            char* end = nullptr;
            unsigned long va = std::strtoul(tok.c_str(), &end, 16);
            if (*end != '\0') continue;
            if (va >= image_lo) va -= image_lo;
            if (va / 4u < words) listed[va / 4u] = 1u;
        }
        for (std::size_t i = 0; i < words; ++i) g_have[i] = !listed[i];
    }
    std::error_code ec;
    for (const auto& e : std::filesystem::directory_iterator(g_dir, ec)) {
        const std::string name = e.path().filename().string();
        if (name.size() != 8u || !e.is_directory()) continue;
        char* end = nullptr;
        const unsigned long elf = std::strtoul(name.c_str(), &end, 16);
        if (*end != '\0' || elf / 4u >= words) continue;
        for (const auto& f : std::filesystem::directory_iterator(e.path(), ec)) {
            if (f.path().extension() == ".bin") {
                g_have[elf / 4u] = 1u;
                break;
            }
        }
    }
    rt->set_raw_hook_prologue(&capture_prologue);
    return true;
}
