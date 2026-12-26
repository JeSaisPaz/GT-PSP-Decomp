// Headless GT (PSP) host for the lcs-recomp runtime.
// Minimal cooperative kernel/IO/GE front-end to reach the first sceGeListEnqueue.
#include "psprecomp/common.hpp"
#include "psprecomp/elf32.hpp"
#include "psprecomp/runtime.hpp"
#include "gt_trace.hpp"
#include "import_names.inc"
#include "vfs/vfs.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace psprecomp {
void register_generated_functions(Runtime &runtime);
}

using psprecomp::AllegrexContext;
using psprecomp::Runtime;

namespace {

// ---------- logging ----------
std::ofstream g_log;
std::unique_ptr<gt::trace::Writer> g_trace;
std::unordered_map<std::string, std::string> g_import_name_map;
std::string g_trace_path;
std::uint64_t g_trace_max_calls = 0;
bool g_trace_first_ge = false;
std::uint64_t g_call_index = 0;
std::set<std::string> g_seen_unimplemented;
bool g_stop_on_first_ge = true;
std::string g_dump_dir = "work/recomp/logs";

void log_line(const std::string &text) {
    if (g_log) { g_log << text << "\n"; g_log.flush(); }
}

std::string hex32(std::uint32_t v) {
    std::ostringstream s;
    s << "0x" << std::hex << std::setw(8) << std::setfill('0') << v;
    return s.str();
}

std::string import_display_name(const std::string &lib, std::uint32_t nid) {
    const auto key = lib + "|" + hex32(nid);
    const auto it = g_import_name_map.find(key);
    if (it != g_import_name_map.end()) return it->second;
    return lib + "_" + hex32(nid);
}


// ---------- scheduler ----------
enum class ThreadState { Created, Ready, Running, Waiting, Sleeping, Delayed, Completed };

struct ThreadRecord {
    std::string name;
    std::uint32_t entry{};
    std::uint32_t priority{};
    std::uint32_t stack_size{};
    std::uint32_t attributes{};
    std::uint32_t stack_top{};
    std::uint32_t stack_bottom{};
    std::uint32_t kernel_context{};
    ThreadState state{ThreadState::Created};
    std::uint32_t exit_status{};
    std::uint32_t wakeup_count{};
    std::uint64_t delay_until_us{};
    std::uint64_t delay_sequence{};
    AllegrexContext suspended{};
};

struct Continuation {
    std::int32_t uid{};
    AllegrexContext context{};
    std::uint64_t ready_sequence{};
};

struct ThreadTable {
    std::int32_t next_uid{1};
    std::int32_t current_uid{0};
    std::uint32_t next_stack_top{0x0A000000u - 0x10000u};
    std::uint64_t next_ready_sequence{1};
    std::uint64_t next_delay_sequence{1};
    std::unordered_map<std::int32_t, ThreadRecord> threads;
    std::vector<Continuation> continuations;
    std::unordered_map<std::int32_t, std::vector<Continuation>> waiters_end;
};

ThreadTable g_threads;
std::uint64_t g_virtual_time_us = 0;

std::string current_thread_name() {
    auto it = g_threads.threads.find(g_threads.current_uid);
    return it != g_threads.threads.end() ? it->second.name : std::string("module_start");
}
std::uint64_t g_dispatch_count = 0;
std::chrono::steady_clock::time_point g_wall_start;
double g_wall_limit = 0;

std::uint32_t thread_priority(std::int32_t uid) {
    auto it = g_threads.threads.find(uid);
    return it == g_threads.threads.end() ? 0xFFFFFFFFu : it->second.priority;
}

void enqueue_continuation(std::int32_t uid, const AllegrexContext &ctx) {
    auto it = g_threads.threads.find(uid);
    if (it == g_threads.threads.end()) return;
    it->second.state = ThreadState::Ready;
    g_threads.continuations.push_back({uid, ctx, g_threads.next_ready_sequence++});
}

auto best_ready() {
    return std::min_element(g_threads.continuations.begin(), g_threads.continuations.end(),
        [](const Continuation &a, const Continuation &b) {
            const auto pa = thread_priority(a.uid);
            const auto pb = thread_priority(b.uid);
            if (pa != pb) return pa < pb;
            return a.ready_sequence < b.ready_sequence;
        });
}

void promote_expired_delays() {
    for (auto &[uid, t] : g_threads.threads) {
        if (t.state == ThreadState::Delayed && t.delay_until_us <= g_virtual_time_us) {
            enqueue_continuation(uid, t.suspended);
        }
    }
}

bool activate_next_thread(Runtime &rt, AllegrexContext &ctx, const char *reason) {
    (void)reason;
    promote_expired_delays();
    auto &cs = g_threads.continuations;
    cs.erase(std::remove_if(cs.begin(), cs.end(), [](const Continuation &c) {
        auto it = g_threads.threads.find(c.uid);
        return it == g_threads.threads.end() || it->second.state == ThreadState::Completed;
    }), cs.end());
    if (cs.empty()) {
        std::uint64_t earliest = UINT64_MAX;
        for (const auto &[uid, t] : g_threads.threads) {
            (void)uid;
            if (t.state == ThreadState::Delayed) earliest = std::min(earliest, t.delay_until_us);
        }
        if (earliest != UINT64_MAX) {
            g_virtual_time_us = std::max(g_virtual_time_us, earliest);
            promote_expired_delays();
        }
    }
    if (cs.empty()) {
        rt.stop(std::string("deadlock: no ready threads (") + reason + ") at " + hex32(ctx.pc));
        return false;
    }
    auto best = best_ready();
    Continuation chosen = *best;
    cs.erase(best);
    g_threads.current_uid = chosen.uid;
    auto it = g_threads.threads.find(chosen.uid);
    if (it != g_threads.threads.end()) {
        it->second.state = ThreadState::Running;
        psprecomp::set_runtime_thread_identity(chosen.uid, it->second.name);
    }
    ctx = chosen.context;
    return true;
}

AllegrexContext wait_context(const AllegrexContext &ctx, std::uint32_t retval = 0u) {
    AllegrexContext saved = ctx;
    saved.set_gpr(2, retval);
    saved.pc = ctx.gpr[31];
    return saved;
}

bool delay_current_thread(Runtime &rt, AllegrexContext &ctx, std::uint32_t us) {
    auto it = g_threads.threads.find(g_threads.current_uid);
    if (it == g_threads.threads.end()) { ctx.set_gpr(2, 0x80020198u); return false; }
    ThreadRecord &t = it->second;
    t.state = ThreadState::Delayed;
    t.suspended = wait_context(ctx, 0u);
    t.delay_until_us = g_virtual_time_us + us;
    t.delay_sequence = g_threads.next_delay_sequence++;
    if (!activate_next_thread(rt, ctx, "delay")) return false;
    return true;
}

void complete_current_thread(Runtime &rt, AllegrexContext &ctx) {
    const std::int32_t uid = g_threads.current_uid;
    if (auto it = g_threads.threads.find(uid); it != g_threads.threads.end()) {
        it->second.state = ThreadState::Completed;
        it->second.exit_status = ctx.gpr[4];
        if (it->second.name == "user_main" || uid == 0)
            log_line("[thread] completed \"" + it->second.name + "\" uid=" + std::to_string(uid));
    }
    if (auto w = g_threads.waiters_end.find(uid); w != g_threads.waiters_end.end()) {
        for (auto &waiter : w->second) {
            waiter.context.set_gpr(2, 0u);
            enqueue_continuation(waiter.uid, waiter.context);
        }
        g_threads.waiters_end.erase(w);
    }
    if (!activate_next_thread(rt, ctx, "thread-complete") && !rt.stopped())
        rt.stop("All PSP threads completed");
}

bool allocate_thread_stack(std::uint32_t stack_size, std::uint32_t &bottom, std::uint32_t &top) {
    top = g_threads.next_stack_top & ~0xFFu;
    if (top < stack_size) return false;
    bottom = top - stack_size;
    if (bottom < 0x08E00000u) return false;
    g_threads.next_stack_top = bottom;
    return true;
}

void psp_thread_return(Runtime &rt, AllegrexContext &ctx) { complete_current_thread(rt, ctx); }

// ---------- memory partitions ----------
struct PartitionBlock { std::string name; std::uint32_t address; std::uint32_t size; };
struct PartitionTable {
    std::int32_t next_uid{0x100};
    std::uint32_t next_address{};
    std::unordered_map<std::int32_t, PartitionBlock> blocks;
} g_partitions;

struct MemoryBlock { std::uint32_t address; std::uint32_t size; };
struct MemoryBlockTable {
    std::int32_t next_uid{0x1000};
    std::map<std::int32_t, MemoryBlock> blocks;
    std::vector<std::pair<std::uint32_t, std::uint32_t>> free_ranges;
} g_memblk;

std::uint32_t alloc_persistent_block(Runtime &rt, std::uint32_t size, std::uint32_t alignment = 0x100u) {
    if (size == 0u) return 0u;
    const std::uint32_t aligned = (size + alignment - 1u) & ~(alignment - 1u);
    for (auto it = g_memblk.free_ranges.begin(); it != g_memblk.free_ranges.end(); ++it) {
        if (it->second < aligned) continue;
        const std::uint32_t start = it->first;
        const std::uint32_t end = start + it->second;
        const std::uint32_t addr = (start + alignment - 1u) & ~(alignment - 1u);
        if (addr + aligned > end) continue;
        if (addr == start && addr + aligned == end) g_memblk.free_ranges.erase(it);
        else if (addr == start) { it->first = addr + aligned; it->second = end - (addr + aligned); }
        else {
            it->second = addr - start;
            if (addr + aligned < end) g_memblk.free_ranges.emplace_back(addr + aligned, end - (addr + aligned));
        }
        rt.memory().zero(addr, aligned);
        return addr;
    }
    const std::uint32_t addr = (g_partitions.next_address + alignment - 1u) & ~(alignment - 1u);
    if (!rt.memory().contains(addr, aligned)) return 0u;
    g_partitions.next_address = addr + aligned;
    rt.memory().zero(addr, aligned);
    return addr;
}

// ---------- semaphores / flags / callbacks ----------
struct SemWaiter { std::int32_t uid; AllegrexContext ctx; std::int32_t requested; };
struct Semaphore { std::string name; std::int32_t count; std::int32_t maximum; std::vector<SemWaiter> waiters; };
struct SemTable { std::int32_t next_uid{0x300}; std::unordered_map<std::int32_t, Semaphore> sems; } g_sems;

struct LwMutexWaiter { std::int32_t uid; std::uint32_t lock_count; std::uint32_t timeout_ptr; AllegrexContext ctx; };
struct LwMutexState {
    std::uint32_t workarea{};
    std::int32_t lock_level{};
    std::int32_t lock_thread{};
    std::uint32_t attr{};
    std::int32_t uid{};
    std::vector<LwMutexWaiter> waiters;
};
struct LwMutexTable { std::int32_t next_uid{0x500}; std::unordered_map<std::uint32_t, LwMutexState> muxes; } g_lwmux;
struct PlainMutex { std::string name; std::uint32_t attr{}; std::int32_t count{}; std::int32_t owner{-1}; std::vector<LwMutexWaiter> waiters; };
struct PlainMutexTable { std::int32_t next_uid{0x200}; std::unordered_map<std::int32_t, PlainMutex> entries; } g_mutexes;
void write_lw_workarea(Runtime &rt, const LwMutexState &m) {
    if (!rt.memory().contains(m.workarea, 40u)) return;
    rt.memory().store32(m.workarea + 0u, static_cast<std::uint32_t>(m.lock_level));
    rt.memory().store32(m.workarea + 4u, static_cast<std::uint32_t>(m.lock_thread));
    rt.memory().store32(m.workarea + 8u, m.attr);
    rt.memory().store32(m.workarea + 12u, static_cast<std::uint32_t>(m.waiters.size()));
    rt.memory().store32(m.workarea + 16u, static_cast<std::uint32_t>(m.uid));
}
bool lw_try_acquire(Runtime &rt, LwMutexState &m, std::uint32_t lock_count) {
    const std::int32_t cur = g_threads.current_uid;
    if (m.lock_level == 0 || m.lock_thread == cur) {
        m.lock_level += static_cast<std::int32_t>(lock_count);
        m.lock_thread = cur;
        write_lw_workarea(rt, m);
        return true;
    }
    return false;
}
void lw_wake_waiter(Runtime &rt, LwMutexState &m) {
    if (m.waiters.empty() || m.lock_level > 0) return;
    std::size_t best = 0;
    if ((m.attr & 0x100u) != 0u) {
        for (std::size_t i = 1; i < m.waiters.size(); ++i)
            if (thread_priority(m.waiters[i].uid) < thread_priority(m.waiters[best].uid)) best = i;
    }
    const LwMutexWaiter w = m.waiters[best];
    m.waiters.erase(m.waiters.begin() + static_cast<std::ptrdiff_t>(best));
    m.lock_level = static_cast<std::int32_t>(w.lock_count);
    m.lock_thread = w.uid;
    write_lw_workarea(rt, m);
    AllegrexContext resumed = w.ctx;
    resumed.set_gpr(2, 0u);
    enqueue_continuation(w.uid, resumed);
}

struct FlagWaiter { std::int32_t uid; AllegrexContext ctx; std::uint32_t bits; std::uint32_t mode; std::uint32_t out; };
struct EventFlag { std::string name; std::uint32_t attr; std::uint32_t pattern; std::vector<FlagWaiter> waiters; };
struct FlagTable { std::int32_t next_uid{0x600}; std::unordered_map<std::int32_t, EventFlag> flags; } g_flags;

struct Callback { std::string name; std::uint32_t function; std::uint32_t arg; std::uint32_t notify_count; std::uint32_t notify_arg; };
struct CallbackTable { std::int32_t next_uid{0x200}; std::unordered_map<std::int32_t, Callback> cbs; } g_callbacks;

// ---------- interrupts ----------
struct SubIntr { std::uint32_t handler; std::uint32_t arg; bool enabled; };
std::map<std::uint32_t, SubIntr> g_subintrs; // key intno<<8 | subno
bool g_interrupts_suspended = false;

enum class AsyncKind { SubInterrupt, UserCallback };
struct AsyncFrame {
    AllegrexContext resume{};
    AsyncKind kind{AsyncKind::SubInterrupt};
    std::vector<std::uint32_t> handler_keys;
    std::size_t next_handler{};
    std::uint64_t delay_us{};
    bool vblank_wait{};
};
std::unordered_map<std::int32_t, std::vector<AsyncFrame>> g_async_frames;

bool in_vblank_interrupt() {
    const auto it = g_async_frames.find(g_threads.current_uid);
    return it != g_async_frames.end() && !it->second.empty() &&
           it->second.back().kind == AsyncKind::SubInterrupt;
}

void gt_callback_return(Runtime &rt, AllegrexContext &ctx) {
    const std::int32_t uid = g_threads.current_uid;
    auto it = g_async_frames.find(uid);
    if (it == g_async_frames.end() || it->second.empty()) {
        rt.stop("PSP callback return without saved context");
        return;
    }
    AsyncFrame &frame = it->second.back();
    if (frame.kind == AsyncKind::SubInterrupt) {
        ++frame.next_handler;
        while (frame.next_handler < frame.handler_keys.size()) {
            const std::uint32_t key = frame.handler_keys[frame.next_handler];
            const auto sub = g_subintrs.find(key);
            if (sub == g_subintrs.end() || !sub->second.enabled || sub->second.handler == 0u) {
                ++frame.next_handler;
                continue;
            }
            ctx.set_gpr(4, key & 0xFFu);
            ctx.set_gpr(5, sub->second.arg);
            ctx.set_gpr(31, 0x00000004u);
            ctx.pc = sub->second.handler;
            return;
        }
        ctx = frame.resume;
        it->second.pop_back();
        if (it->second.empty()) g_async_frames.erase(it);
        if (auto cur = g_threads.threads.find(uid); cur != g_threads.threads.end())
            cur->second.state = ThreadState::Running;
        return;
    }
    // User callback frame: restore the suspended call context.
    ctx = frame.resume;
    it->second.pop_back();
    if (it->second.empty()) g_async_frames.erase(it);
    if (auto cur = g_threads.threads.find(uid); cur != g_threads.threads.end()) cur->second.state = ThreadState::Running;
}

bool dispatch_vblank_interrupt(Runtime &rt, AllegrexContext &ctx, std::uint64_t delay_us) {
    std::vector<std::uint32_t> keys;
    for (const auto &[key, sub] : g_subintrs) {
        if ((key >> 8u) != 30u || !sub.enabled || sub.handler == 0u) continue;
        keys.push_back(key);
    }
    if (keys.empty()) return false;
    auto current = g_threads.threads.find(g_threads.current_uid);
    if (current == g_threads.threads.end()) return false;
    auto &frames = g_async_frames[g_threads.current_uid];
    if (!frames.empty()) return false;
    AsyncFrame frame{};
    frame.resume = wait_context(ctx, 0u);
    frame.kind = AsyncKind::SubInterrupt;
    frame.handler_keys = keys;
    frame.delay_us = delay_us;
    frames.push_back(frame);
    const std::uint32_t first_key = keys.front();
    const auto first = g_subintrs.find(first_key);
    AllegrexContext handler = ctx;
    handler.set_gpr(4, first_key & 0xFFu);
    handler.set_gpr(5, first->second.arg);
    handler.set_gpr(31, 0x00000004u);
    handler.pc = first->second.handler;
    current->second.state = ThreadState::Delayed;
    current->second.suspended = handler;
    current->second.delay_until_us = g_virtual_time_us + delay_us;
    current->second.delay_sequence = g_threads.next_delay_sequence++;
    if (!activate_next_thread(rt, ctx, "vblank-interrupt"))
        rt.stop("PSP scheduler deadlock while waiting for VBlank interrupt");
    return true;
}

// ---------- IO (gt::vfs::Vfs backed) ----------
gt::vfs::Vfs g_vfs;
bool g_vfs_ready = false;
struct PspIoTable {
    std::int32_t next_fd = 3;
    std::int32_t next_dir_fd = 0x100;
    std::unordered_map<std::int32_t, int> fds;
    std::unordered_map<std::int32_t, int> dirs;
} g_psp_io;
std::ofstream g_path_log;

static int psp_find_vfs_fd(std::int32_t psp_fd) {
    const auto it = g_psp_io.fds.find(psp_fd);
    return it == g_psp_io.fds.end() ? -1 : it->second;
}
static int psp_find_vfs_dir(std::int32_t psp_fd) {
    const auto it = g_psp_io.dirs.find(psp_fd);
    return it == g_psp_io.dirs.end() ? -1 : it->second;
}
static void psp_store_stat(Runtime &rt, std::uint32_t addr, const gt::vfs::Stat &st) {
    static_assert(sizeof(gt::vfs::Stat) == 0x58, "SceIoStat layout");
    const auto *bytes = reinterpret_cast<const std::uint8_t *>(&st);
    rt.memory().copy_in(addr, std::span<const std::uint8_t>(bytes, sizeof(gt::vfs::Stat)));
}

// ---------- GE / display ----------
bool g_first_ge_seen = false;
std::uint32_t g_vblank_count = 0;
bool g_vblank_interrupt_armed = false;

bool flag_matches(const EventFlag &f, std::uint32_t bits, std::uint32_t mode) {
    const bool is_or = (mode & 1u) != 0u;
    if (is_or) return (f.pattern & bits) != 0u;
    return (f.pattern & bits) == bits;
}

void wake_flag_waiters(std::int32_t flag_uid) {
    auto it = g_flags.flags.find(flag_uid);
    if (it == g_flags.flags.end()) return;
    EventFlag &f = it->second;
    for (auto w = f.waiters.begin(); w != f.waiters.end();) {
        if (flag_matches(f, w->bits, w->mode)) {
            std::uint32_t result = f.pattern;
            if ((w->mode & 0x10u) != 0u) f.pattern &= ~w->bits;
            if (w->out != 0u) {
                // SceKernelEventFlagInfo? WaitEventFlag writes result to out pointer if non-null
                // (SceUInt*). We have no Runtime here; store in ctx? skip.
            }
            w->ctx.set_gpr(2, 0u);
            enqueue_continuation(w->uid, w->ctx);
            w = f.waiters.erase(w);
        } else ++w;
    }
}

} // namespace

int main(int argc, char **argv) {
    std::filesystem::path elf_path = "build/EBOOT.dec.BIN";
    std::filesystem::path game_root = "ISO/Gran Turismo.iso";
    std::uint64_t max_dispatches = std::numeric_limits<std::uint64_t>::max();
    std::string log_path = "work/recomp/logs/run.log";
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        if (arg == "--elf" && i + 1 < argc) elf_path = argv[++i];
        else if (arg == "--game" && i + 1 < argc) game_root = argv[++i];
        else if (arg == "--max-dispatches" && i + 1 < argc) max_dispatches = std::strtoull(argv[++i], nullptr, 0);
        else if (arg == "--max-seconds" && i + 1 < argc) g_wall_limit = std::strtod(argv[++i], nullptr);
        else if (arg == "--log" && i + 1 < argc) log_path = argv[++i];
        else if (arg == "--dump-dir" && i + 1 < argc) g_dump_dir = argv[++i];
        else if (arg == "--trace" && i + 1 < argc) g_trace_path = argv[++i];
        else if (arg == "--trace-max-calls" && i + 1 < argc) g_trace_max_calls = std::strtoull(argv[++i], nullptr, 0);
        else if (arg == "--keep-running") g_stop_on_first_ge = false;
        else std::cerr << "Ignoring unrecognised argument \"" << arg << "\"\n";
    }
    std::filesystem::create_directories(std::filesystem::path(log_path).parent_path());
    std::filesystem::create_directories(std::filesystem::path(g_dump_dir));
    std::filesystem::create_directories("work/recomp/memstick/PSP/SAVEDATA");
    g_log.open(log_path, std::ios::out | std::ios::trunc);
    try {
        g_vfs.mount("disc0:", game_root);
        g_vfs.mount("umd0:", game_root);
        g_vfs.mount("ms0:", "work/recomp/memstick");
        if (std::filesystem::is_directory("mods")) g_vfs.add_override_dir("mods");
        g_vfs_ready = true;
    } catch (const std::exception &ex) {
        log_line(std::string("[vfs] mount failed: ") + ex.what());
        std::cerr << "vfs mount failed: " << ex.what() << "\n";
        return 1;
    }
    g_path_log.open("work/recomp/logs/io_paths.log", std::ios::out | std::ios::trunc);

    try {
        auto elf = psprecomp::Elf32Image::from_file(elf_path);
        Runtime rt;
        rt.set_game_root(game_root);
        const auto stats = elf.load_and_relocate(rt.memory(), psprecomp::kDefaultPspUserLoadBase);
        log_line("[boot] loaded " + elf_path.string() + " relocations=" + std::to_string(stats.total));

        for (const auto &e : kGtImportNames)
            g_import_name_map[std::string(e.lib) + "|" + hex32(e.nid)] = e.name;
        if (!g_trace_path.empty()) {
            g_trace = std::make_unique<gt::trace::Writer>(g_trace_path, "gt-runtime", "m2", "boot_to_first_ge");
            g_trace->set_guest_memory(rt.memory().bytes().data(), 0x08000000u, rt.memory().bytes().size());
            log_line("[trace] writing " + g_trace_path);
        }
        psprecomp::register_generated_functions(rt);
        log_line("[boot] registered generated functions=" + std::to_string(rt.function_count()));

        auto module = elf.find_module_info(rt.memory(), psprecomp::kDefaultPspUserLoadBase);
        if (!module) throw psprecomp::Error("module info not found");

        // Register a generic stub for every imported NID first, then override the ones we implement.
        // (run() calls stop() on a missing HLE import, so no import may be left unregistered.)
        auto reg = [&rt](std::string lib, std::uint32_t nid,
                         std::function<void(Runtime &, AllegrexContext &)> fn) {
            if (!g_trace) {
                rt.register_hle(lib, nid, std::move(fn));
                return;
            }
            std::string name = import_display_name(lib, nid);
            rt.register_hle(lib, nid,
                [lib, nid, name, fn = std::move(fn)](Runtime &r, AllegrexContext &ctx) {
                    const std::uint32_t a[4] = {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]};
                    const std::int32_t tid = g_threads.current_uid;
                    const std::string tname = current_thread_name();
                    const auto token = psprecomp::capture_runtime_execution_context();
                    fn(r, ctx);
                    std::optional<std::uint32_t> ret;
                    if (psprecomp::runtime_execution_context_matches(token)) ret = ctx.gpr[2];
                    if (g_trace) {
                        g_trace->call(lib, nid, name, a, ret, tid, tname, g_virtual_time_us);
                        if (name == "sceGeListEnQueue" && !g_trace_first_ge) {
                            g_trace_first_ge = true;
                            g_trace->state("first_ge", r.cpu().pc, g_virtual_time_us, tid, tname);
                        }
                        if (g_trace_max_calls != 0u && g_trace->calls() >= g_trace_max_calls)
                            r.stop("trace call limit reached");
                    }
                });
        };
        const auto imports = elf.scan_imports(rt.memory(), *module);
        for (const auto &imp : imports) {
            std::string key = imp.library + "::" + hex32(imp.nid);
            reg(imp.library, imp.nid,
                [key](Runtime &, AllegrexContext &ctx) {
                    if (g_seen_unimplemented.insert(key).second)
                        log_line("[unimplemented] " + key + " a0=" + hex32(ctx.gpr[4]) +
                                 " a1=" + hex32(ctx.gpr[5]) + " a2=" + hex32(ctx.gpr[6]) +
                                 " a3=" + hex32(ctx.gpr[7]));
                    ctx.set_gpr(2, 0u);
                });
        }
        log_line("[boot] imports registered=" + std::to_string(imports.size()));

        // User arena begins after the ELF image.
        std::uint64_t image_end = 0;
        for (std::size_t i = 0; i < elf.segments().size(); ++i) {
            const auto &seg = elf.segments()[i];
            if (seg.type != 1u) continue;
            image_end = std::max<std::uint64_t>(image_end,
                elf.segment_runtime_address(i, psprecomp::kDefaultPspUserLoadBase) + seg.memory_size);
        }
        g_partitions.next_address = static_cast<std::uint32_t>((image_end + 0xFFFu) & ~0xFFFull);
        log_line("[boot] user arena=" + hex32(g_partitions.next_address) + " gp=" + hex32(module->gp));

        // Seed the module_start thread (uid 0) like the LCS profile.
        ThreadRecord main_thread{};
        main_thread.name = "module_start";
        main_thread.priority = 32;
        main_thread.stack_size = 0x10000u;
        main_thread.stack_top = 0x0A000000u;
        main_thread.stack_bottom = main_thread.stack_top - main_thread.stack_size;
        main_thread.kernel_context = main_thread.stack_top - 0x100u;
        main_thread.state = ThreadState::Running;
        g_threads.next_stack_top = main_thread.stack_bottom;
        if (!rt.memory().contains(main_thread.stack_bottom, main_thread.stack_size))
            throw psprecomp::Error("module_start stack outside user RAM");
        rt.memory().zero(main_thread.stack_bottom, main_thread.stack_size);
        rt.memory().store32(main_thread.stack_bottom, 0u);
        rt.memory().store32(main_thread.kernel_context + 0xC0u, 0u);
        rt.memory().store32(main_thread.kernel_context + 0xC8u, main_thread.stack_bottom);
        rt.memory().store32(main_thread.kernel_context + 0xF8u, 0xFFFFFFFFu);
        rt.memory().store32(main_thread.kernel_context + 0xFCu, 0xFFFFFFFFu);
        g_threads.threads.emplace(0, main_thread);

        rt.register_function(0x00000000u, &psp_thread_return, "psp_thread_return");
        rt.register_function(0x00000004u, &gt_callback_return, "psp_callback_return");

        // ---------- HLE: SysMem ----------
        reg("SysMemUserForUser", 0x7591C7DBu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("SysMemUserForUser", 0xF77D77CBu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("SysMemUserForUser", 0xA291F107u, [](Runtime &, AllegrexContext &ctx) {
            const std::uint32_t low = (g_partitions.next_address + 0xFFu) & ~0xFFu;
            const std::uint32_t high = g_threads.next_stack_top & ~0xFFu;
            ctx.set_gpr(2, high > low ? high - low : 0u);
        });
        reg("SysMemUserForUser", 0x237DBD4Fu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string name = ctx.gpr[5] != 0u ? rt.memory().read_c_string(ctx.gpr[5], 128u) : "partition";
            const std::uint32_t size = ctx.gpr[7];
            const std::uint32_t aligned = (size + 0xFFu) & ~0xFFu;
            std::uint32_t addr = (g_partitions.next_address + 0xFFu) & ~0xFFu;
            if (aligned == 0u || !rt.memory().contains(addr, aligned)) {
                log_line("[sysmem] alloc partition fail name=" + name + " size=" + hex32(size));
                ctx.set_gpr(2, 0x80020190u);
                return;
            }
            rt.memory().zero(addr, aligned);
            const std::int32_t uid = g_partitions.next_uid++;
            g_partitions.blocks.emplace(uid, PartitionBlock{name, addr, aligned});
            g_partitions.next_address = addr + aligned;
            log_line("[sysmem] alloc partition uid=" + std::to_string(uid) + " name=" + name +
                     " addr=" + hex32(addr) + " size=" + hex32(size));
            ctx.set_gpr(2, static_cast<std::uint32_t>(uid));
        });
        reg("SysMemUserForUser", 0x9D9A5BA1u, [](Runtime &, AllegrexContext &ctx) {
            auto it = g_partitions.blocks.find(static_cast<std::int32_t>(ctx.gpr[4]));
            ctx.set_gpr(2, it == g_partitions.blocks.end() ? 0u : it->second.address);
        });
        reg("SysMemUserForUser", 0xB6D61D02u, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, g_partitions.blocks.erase(static_cast<std::int32_t>(ctx.gpr[4])) == 1u ? 0u : 0x800200CBu);
        });
        reg("SysMemUserForUser", 0x13A5ABEFu, [](Runtime &rt, AllegrexContext &ctx) {
            log_line("[sysmem] printf: " + rt.memory().read_c_string(ctx.gpr[4], 512u));
            ctx.set_gpr(2, 0u);
        });
        reg("SysMemUserForUser", 0x91DE343Cu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("SysMemUserForUser", 0xFE707FDFu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string name = ctx.gpr[4] != 0u ? rt.memory().read_c_string(ctx.gpr[4], 128u) : "";
            const std::uint32_t size = ctx.gpr[6];
            const std::uint32_t addr = alloc_persistent_block(rt, size);
            if (addr == 0u) {
                log_line("[sysmem] alloc memblock fail name=" + name + " size=" + hex32(size));
                ctx.set_gpr(2, 0x80020190u);
                return;
            }
            const std::int32_t uid = g_memblk.next_uid++;
            g_memblk.blocks.emplace(uid, MemoryBlock{addr, (size + 0xFFu) & ~0xFFu});
            log_line("[sysmem] alloc memblock uid=" + std::to_string(uid) + " name=" + name +
                     " addr=" + hex32(addr) + " size=" + hex32(size));
            ctx.set_gpr(2, static_cast<std::uint32_t>(uid));
        });
        reg("SysMemUserForUser", 0xDB83A952u, [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_memblk.blocks.find(static_cast<std::int32_t>(ctx.gpr[4]));
            if (it == g_memblk.blocks.end()) { ctx.set_gpr(2, 0x800200CBu); return; }
            if (ctx.gpr[5] != 0u && rt.memory().contains(ctx.gpr[5], 4u))
                rt.memory().store32(ctx.gpr[5], it->second.address);
            ctx.set_gpr(2, 0u);
        });
        reg("SysMemUserForUser", 0x50F61D8Au, [](Runtime &, AllegrexContext &ctx) {
            auto it = g_memblk.blocks.find(static_cast<std::int32_t>(ctx.gpr[4]));
            if (it == g_memblk.blocks.end()) { ctx.set_gpr(2, 0x800200CBu); return; }
            g_memblk.free_ranges.emplace_back(it->second.address, it->second.size);
            // merge adjacent free ranges
            std::sort(g_memblk.free_ranges.begin(), g_memblk.free_ranges.end());
            std::vector<std::pair<std::uint32_t, std::uint32_t>> merged;
            for (const auto &r : g_memblk.free_ranges) {
                if (!merged.empty() && r.first <= merged.back().first + merged.back().second)
                    merged.back().second = std::max(merged.back().second, r.first + r.second - merged.back().first);
                else merged.push_back(r);
            }
            g_memblk.free_ranges = std::move(merged);
            g_memblk.blocks.erase(it);
            ctx.set_gpr(2, 0u);
        });

        // ---------- HLE: ThreadMan ----------
        reg("ThreadManForUser", 0x446D8DE6u, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string name = ctx.gpr[4] != 0u ? rt.memory().read_c_string(ctx.gpr[4], 128u) : "unnamed";
            const std::uint32_t requested_stack = ctx.gpr[7];
            if (requested_stack < 0x200u) { ctx.set_gpr(2, 0x80020194u); return; }
            const std::uint32_t stack_size = (requested_stack + 0xFFu) & ~0xFFu;
            std::uint32_t bottom = 0, top = 0;
            if (!allocate_thread_stack(stack_size, bottom, top) || !rt.memory().contains(bottom, stack_size)) {
                log_line("[thread] create fail \"" + name + "\" stack=" + hex32(stack_size));
                ctx.set_gpr(2, 0x80020190u);
                return;
            }
            ThreadRecord rec{};
            rec.name = name;
            rec.entry = ctx.gpr[5];
            rec.priority = ctx.gpr[6];
            rec.stack_size = stack_size;
            rec.attributes = ctx.gpr[8];
            rec.stack_top = top;
            rec.stack_bottom = bottom;
            rec.kernel_context = top - 0x100u;
            rec.state = ThreadState::Created;
            const std::int32_t uid = g_threads.next_uid++;
            rt.memory().zero(bottom, stack_size);
            rt.memory().store32(bottom, static_cast<std::uint32_t>(uid));
            rt.memory().store32(rec.kernel_context + 0xC0u, static_cast<std::uint32_t>(uid));
            rt.memory().store32(rec.kernel_context + 0xC8u, bottom);
            rt.memory().store32(rec.kernel_context + 0xF8u, 0xFFFFFFFFu);
            rt.memory().store32(rec.kernel_context + 0xFCu, 0xFFFFFFFFu);
            g_threads.threads.emplace(uid, std::move(rec));
            log_line("[thread] create uid=" + std::to_string(uid) + " name=" + name +
                     " entry=" + hex32(ctx.gpr[5]) + " prio=" + std::to_string(ctx.gpr[6]) +
                     " stack=" + hex32(stack_size) + " bottom=" + hex32(bottom) +
                     " top=" + hex32(top) + " kctx=" + hex32(rec.kernel_context));
            ctx.set_gpr(2, static_cast<std::uint32_t>(uid));
        });
        reg("ThreadManForUser", 0xF475845Du, [](Runtime &rt, AllegrexContext &ctx) {
            const auto uid = static_cast<std::int32_t>(ctx.gpr[4]);
            auto it = g_threads.threads.find(uid);
            if (it == g_threads.threads.end() || it->second.state != ThreadState::Created) {
                ctx.set_gpr(2, 0x80020198u);
                return;
            }
            ThreadRecord &t = it->second;
            const std::uint32_t arg_size = ctx.gpr[5];
            const std::uint32_t arg_ptr = ctx.gpr[6];
            log_line("[thread] start uid=" + std::to_string(uid) + " name=" + t.name +
                     " arglen=" + hex32(arg_size) + " argp=" + hex32(arg_ptr) +
                     " stack_bottom=" + hex32(t.stack_bottom) + " stack_top=" + hex32(t.stack_top));
            std::uint32_t sp = t.kernel_context;
            AllegrexContext next{};
            if (arg_ptr != 0u && arg_size != 0u) {
                const std::uint32_t aligned_args = (arg_size + 0xFu) & ~0xFu;
                if (sp < t.stack_bottom + aligned_args + 64u || !rt.memory().contains(arg_ptr, arg_size)) {
                    ctx.set_gpr(2, 0x800200D3u);
                    return;
                }
                sp -= aligned_args;
                std::vector<std::uint8_t> args(arg_size);
                rt.memory().copy_out(arg_ptr, args);
                rt.memory().copy_in(sp, args);
                next.set_gpr(4, arg_size);
                next.set_gpr(5, sp);
            } else {
                next.set_gpr(4, 0u);
                next.set_gpr(5, 0u);
            }
            sp -= 64u;
            next.set_gpr(26, t.kernel_context);
            next.set_gpr(28, ctx.gpr[28]);
            next.set_gpr(29, sp);
            next.set_gpr(30, sp);
            next.set_gpr(31, 0u);
            next.pc = t.entry;
            log_line("[thread] start uid=" + std::to_string(uid) + " name=" + t.name +
                     " entry=" + hex32(t.entry) + " prio=" + std::to_string(t.priority));
            const std::int32_t caller = g_threads.current_uid;
            if (t.priority < thread_priority(caller)) {
                AllegrexContext saved = ctx;
                saved.set_gpr(2, 0u);
                saved.pc = ctx.gpr[31];
                enqueue_continuation(caller, saved);
                enqueue_continuation(uid, next);
                (void)activate_next_thread(rt, ctx, "thread-start");
            } else {
                enqueue_continuation(uid, next);
                ctx.set_gpr(2, 0u);
            }
        });
        reg("ThreadManForUser", 0x293B45B8u, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, static_cast<std::uint32_t>(g_threads.current_uid));
        });
        reg("ThreadManForUser", 0x369ED59Du, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, static_cast<std::uint32_t>(g_virtual_time_us));
        });
        reg("ThreadManForUser", 0x82BC5777u, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, static_cast<std::uint32_t>(g_virtual_time_us));
            ctx.set_gpr(3, static_cast<std::uint32_t>(g_virtual_time_us >> 32u));
        });
        reg("ThreadManForUser", 0x809CE29Bu, [](Runtime &rt, AllegrexContext &ctx) {
            complete_current_thread(rt, ctx);
        });
        reg("ThreadManForUser", 0xAA73C935u, [](Runtime &rt, AllegrexContext &ctx) {
            complete_current_thread(rt, ctx);
        });
        reg("ThreadManForUser", 0xCEADEB47u, [](Runtime &rt, AllegrexContext &ctx) {
            if (!delay_current_thread(rt, ctx, ctx.gpr[4])) return;
        });
        reg("ThreadManForUser", 0x68DA9E36u, [](Runtime &rt, AllegrexContext &ctx) {
            if (!delay_current_thread(rt, ctx, ctx.gpr[4])) return;
        });
        reg("ThreadManForUser", 0x9ACE131Eu, [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_threads.threads.find(g_threads.current_uid);
            if (it == g_threads.threads.end()) return;
            if (it->second.wakeup_count != 0u) { --it->second.wakeup_count; ctx.set_gpr(2, 0u); return; }
            it->second.state = ThreadState::Sleeping;
            it->second.suspended = wait_context(ctx, 0u);
            (void)activate_next_thread(rt, ctx, "sleep");
        });
        reg("ThreadManForUser", 0x82826F70u, [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_threads.threads.find(g_threads.current_uid);
            if (it == g_threads.threads.end()) return;
            if (it->second.wakeup_count != 0u) { --it->second.wakeup_count; ctx.set_gpr(2, 0u); return; }
            it->second.state = ThreadState::Sleeping;
            it->second.suspended = wait_context(ctx, 0u);
            (void)activate_next_thread(rt, ctx, "sleep-cb");
        });
        reg("ThreadManForUser", 0xD59EAD2Fu, [](Runtime &, AllegrexContext &ctx) {
            auto it = g_threads.threads.find(static_cast<std::int32_t>(ctx.gpr[4]));
            if (it == g_threads.threads.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            if (it->second.state == ThreadState::Delayed || it->second.state == ThreadState::Sleeping) {
                enqueue_continuation(it->first, it->second.suspended);
            } else ++it->second.wakeup_count;
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0x278C0DF5u, [](Runtime &rt, AllegrexContext &ctx) {
            const auto target = static_cast<std::int32_t>(ctx.gpr[4]);
            auto it = g_threads.threads.find(target);
            if (it == g_threads.threads.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            if (it->second.state == ThreadState::Completed) { ctx.set_gpr(2, 0u); return; }
            g_threads.waiters_end[target].push_back({g_threads.current_uid, wait_context(ctx, 0u), 0});
            if (auto cur = g_threads.threads.find(g_threads.current_uid); cur != g_threads.threads.end()) {
                cur->second.state = ThreadState::Waiting;
            }
            (void)activate_next_thread(rt, ctx, "wait-thread-end");
        });
        reg("ThreadManForUser", 0x383F7BCCu, [](Runtime &rt, AllegrexContext &ctx) {
            const auto uid = static_cast<std::int32_t>(ctx.gpr[4]);
            auto it = g_threads.threads.find(uid);
            if (it == g_threads.threads.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            if (uid == g_threads.current_uid) { complete_current_thread(rt, ctx); return; }
            g_threads.threads.erase(it);
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0x9FA03CD3u, [](Runtime &, AllegrexContext &ctx) {
            const auto uid = static_cast<std::int32_t>(ctx.gpr[4]);
            if (uid == g_threads.current_uid) { ctx.set_gpr(2, 0x800201A4u); return; }
            g_threads.threads.erase(uid);
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0x94AA61EEu, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, thread_priority(g_threads.current_uid));
        });
        reg("ThreadManForUser", 0x52089CA1u, [](Runtime &, AllegrexContext &ctx) {
            auto it = g_threads.threads.find(static_cast<std::int32_t>(ctx.gpr[4]));
            ctx.set_gpr(2, it == g_threads.threads.end() ? 0u : (it->second.stack_top - it->second.stack_bottom));
        });
        reg("ThreadManForUser", 0x17C1684Eu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::int32_t requested = static_cast<std::int32_t>(ctx.gpr[4]);
            const std::int32_t uid = requested == 0 ? g_threads.current_uid : requested;
            const auto it = g_threads.threads.find(uid);
            if (it == g_threads.threads.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            const std::uint32_t info = ctx.gpr[5];
            if (info == 0u || !rt.memory().contains(info, 0x68u)) { ctx.set_gpr(2, 0x800200D3u); return; }
            const std::uint32_t size = std::min<std::uint32_t>(rt.memory().load32(info), 0x68u);
            if (size < 0x54u) { ctx.set_gpr(2, 0x800200D2u); return; }
            const ThreadRecord &t = it->second;
            std::uint32_t status = 0x10u;
            switch (t.state) {
            case ThreadState::Running: status = 0x01u; break;
            case ThreadState::Ready: status = 0x02u; break;
            case ThreadState::Waiting:
            case ThreadState::Sleeping:
            case ThreadState::Delayed: status = 0x04u; break;
            case ThreadState::Created:
            case ThreadState::Completed: status = 0x10u; break;
            }
            rt.memory().zero(info + 4u, size - 4u);
            const std::uint32_t name_len = std::min<std::uint32_t>(static_cast<std::uint32_t>(t.name.size()), 31u);
            rt.memory().copy_in(info + 0x04u, std::span<const std::uint8_t>(
                reinterpret_cast<const std::uint8_t *>(t.name.data()), name_len));
            rt.memory().store32(info + 0x24u, t.attributes);
            rt.memory().store32(info + 0x28u, status);
            rt.memory().store32(info + 0x2Cu, t.entry);
            rt.memory().store32(info + 0x30u, t.stack_bottom);
            rt.memory().store32(info + 0x34u, t.stack_size);
            rt.memory().store32(info + 0x38u, ctx.gpr[28]);
            rt.memory().store32(info + 0x3Cu, t.priority);
            rt.memory().store32(info + 0x40u, t.priority);
            rt.memory().store32(info + 0x44u, 0u);
            rt.memory().store32(info + 0x48u, -1);
            rt.memory().store32(info + 0x4Cu, t.wakeup_count);
            rt.memory().store32(info + 0x50u, t.exit_status);
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0xEA748E31u, [](Runtime &, AllegrexContext &ctx) {
            auto it = g_threads.threads.find(g_threads.current_uid);
            if (it != g_threads.threads.end()) it->second.attributes = ctx.gpr[4];
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0x71BC9871u, [](Runtime &rt, AllegrexContext &ctx) {
            std::int32_t uid = static_cast<std::int32_t>(ctx.gpr[4]);
            if (uid == 0) uid = g_threads.current_uid;
            const std::uint32_t priority = ctx.gpr[5];
            if (priority < 8u || priority > 119u) { ctx.set_gpr(2, 0x80020193u); return; }
            auto it = g_threads.threads.find(uid);
            if (it == g_threads.threads.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            if (it->second.state == ThreadState::Created || it->second.state == ThreadState::Completed) {
                ctx.set_gpr(2, 0x800201A2u);
                return;
            }
            it->second.priority = priority;
            const auto best = best_ready();
            if (best != g_threads.continuations.end() &&
                thread_priority(best->uid) < thread_priority(g_threads.current_uid)) {
                const std::int32_t caller = g_threads.current_uid;
                AllegrexContext saved = ctx;
                saved.set_gpr(2, 0u);
                saved.pc = ctx.gpr[31];
                enqueue_continuation(caller, saved);
                (void)activate_next_thread(rt, ctx, "thread-priority");
                return;
            }
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0x9944F31Fu, [](Runtime &rt, AllegrexContext &ctx) {
            // suspend target thread: mark sleeping if not current
            auto it = g_threads.threads.find(static_cast<std::int32_t>(ctx.gpr[4]));
            if (it != g_threads.threads.end() && it->second.state != ThreadState::Completed) {
                it->second.state = ThreadState::Sleeping;
                it->second.suspended = wait_context(ctx, 0u);
            }
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0x75156E8Fu, [](Runtime &, AllegrexContext &ctx) {
            auto it = g_threads.threads.find(static_cast<std::int32_t>(ctx.gpr[4]));
            if (it != g_threads.threads.end() && it->second.state == ThreadState::Sleeping)
                enqueue_continuation(it->first, it->second.suspended);
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0x349D6D6Cu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        // semaphores
        reg("ThreadManForUser", 0xD6DA4BA1u, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string name = ctx.gpr[4] != 0u ? rt.memory().read_c_string(ctx.gpr[4], 128u) : "sem";
            const std::int32_t init = static_cast<std::int32_t>(ctx.gpr[6]);
            const std::int32_t max = static_cast<std::int32_t>(ctx.gpr[7]);
            const std::int32_t uid = g_sems.next_uid++;
            g_sems.sems.emplace(uid, Semaphore{name, init, max, {}});
            log_line("[sema] create uid=" + std::to_string(uid) + " name=" + name +
                     " init=" + std::to_string(init) + " max=" + std::to_string(max));
            ctx.set_gpr(2, static_cast<std::uint32_t>(uid));
        });
        reg("ThreadManForUser", 0x28B6489Cu, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, g_sems.sems.erase(static_cast<std::int32_t>(ctx.gpr[4])) == 1u ? 0u : 0x80020198u);
        });
        reg("ThreadManForUser", 0x3F53E640u, [](Runtime &, AllegrexContext &ctx) {
            auto it = g_sems.sems.find(static_cast<std::int32_t>(ctx.gpr[4]));
            if (it == g_sems.sems.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            const std::int32_t signal = static_cast<std::int32_t>(ctx.gpr[5]);
            static int dbg_sig = 0;
            if (dbg_sig++ < 40) log_line("[semadbg] signal uid=" + std::to_string(ctx.gpr[4]) + " name=" + it->second.name + " n=" + std::to_string(signal) + " count=" + std::to_string(it->second.count) + " thread=" + std::to_string(g_threads.current_uid));
            it->second.count += signal;
            auto &ws = it->second.waiters;
            for (auto w = ws.begin(); w != ws.end();) {
                if (it->second.count >= w->requested) {
                    it->second.count -= w->requested;
                    w->ctx.set_gpr(2, 0u);
                    enqueue_continuation(w->uid, w->ctx);
                    w = ws.erase(w);
                } else ++w;
            }
            ctx.set_gpr(2, 0u);
        });
        auto sem_wait_impl = [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_sems.sems.find(static_cast<std::int32_t>(ctx.gpr[4]));
            if (it == g_sems.sems.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            const std::int32_t signal = static_cast<std::int32_t>(ctx.gpr[5]);
            static int dbg_wait = 0;
            if (dbg_wait++ < 40) log_line("[semadbg] wait uid=" + std::to_string(ctx.gpr[4]) + " name=" + it->second.name + " n=" + std::to_string(signal) + " count=" + std::to_string(it->second.count) + " thread=" + std::to_string(g_threads.current_uid));
            if (it->second.count >= signal) {
                it->second.count -= signal;
                ctx.set_gpr(2, 0u);
                return;
            }
            it->second.waiters.push_back({g_threads.current_uid, wait_context(ctx, 0u), signal});
            if (auto cur = g_threads.threads.find(g_threads.current_uid); cur != g_threads.threads.end())
                cur->second.state = ThreadState::Waiting;
            (void)activate_next_thread(rt, ctx, "wait-sema");
        };
        reg("ThreadManForUser", 0x4E3A1105u, sem_wait_impl);
        reg("ThreadManForUser", 0x6D212BACu, sem_wait_impl);
        reg("ThreadManForUser", 0x58B1F937u, [](Runtime &, AllegrexContext &ctx) {
            auto it = g_sems.sems.find(static_cast<std::int32_t>(ctx.gpr[4]));
            const std::int32_t signal = static_cast<std::int32_t>(ctx.gpr[5]);
            if (it != g_sems.sems.end() && it->second.count >= signal) {
                it->second.count -= signal;
                ctx.set_gpr(2, 0u);
            } else ctx.set_gpr(2, 0x800201A8u);
        });
        // event flags
        reg("ThreadManForUser", 0x55C20A00u, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string name = ctx.gpr[4] != 0u ? rt.memory().read_c_string(ctx.gpr[4], 128u) : "flag";
            const std::int32_t uid = g_flags.next_uid++;
            g_flags.flags.emplace(uid, EventFlag{name, ctx.gpr[5], ctx.gpr[6], {}});
            log_line("[flag] create uid=" + std::to_string(uid) + " name=" + name +
                     " init=" + hex32(ctx.gpr[6]));
            ctx.set_gpr(2, static_cast<std::uint32_t>(uid));
        });
        reg("ThreadManForUser", 0xEF9E4C70u, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, g_flags.flags.erase(static_cast<std::int32_t>(ctx.gpr[4])) == 1u ? 0u : 0x80020198u);
        });
        reg("ThreadManForUser", 0x1FB15A32u, [](Runtime &, AllegrexContext &ctx) {
            const auto uid = static_cast<std::int32_t>(ctx.gpr[4]);
            auto it = g_flags.flags.find(uid);
            if (it == g_flags.flags.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            it->second.pattern |= ctx.gpr[5];
            wake_flag_waiters(uid);
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0x402FCF22u, [](Runtime &rt, AllegrexContext &ctx) {
            const auto uid = static_cast<std::int32_t>(ctx.gpr[4]);
            auto it = g_flags.flags.find(uid);
            if (it == g_flags.flags.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            const std::uint32_t bits = ctx.gpr[5];
            const std::uint32_t mode = ctx.gpr[6];
            const std::uint32_t out = ctx.gpr[7];
            if (flag_matches(it->second, bits, mode)) {
                std::uint32_t result = it->second.pattern;
                if ((mode & 0x10u) != 0u) it->second.pattern &= ~bits;
                if (out != 0u && rt.memory().contains(out, 4u)) rt.memory().store32(out, result);
                ctx.set_gpr(2, 0u);
                return;
            }
            it->second.waiters.push_back({g_threads.current_uid, wait_context(ctx, 0u), bits, mode, out});
            if (auto cur = g_threads.threads.find(g_threads.current_uid); cur != g_threads.threads.end())
                cur->second.state = ThreadState::Waiting;
            (void)activate_next_thread(rt, ctx, "wait-flag");
        });
        reg("ThreadManForUser", 0x328C546Au, [](Runtime &, AllegrexContext &ctx) {
            const auto uid = static_cast<std::int32_t>(ctx.gpr[4]);
            auto it = g_flags.flags.find(uid);
            if (it == g_flags.flags.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            ctx.set_gpr(2, flag_matches(it->second, ctx.gpr[5], ctx.gpr[6]) ? 0u : 0x800201A8u);
        });
        reg("ThreadManForUser", 0x30FD48F0u, [](Runtime &, AllegrexContext &ctx) {
            auto it = g_flags.flags.find(static_cast<std::int32_t>(ctx.gpr[4]));
            if (it != g_flags.flags.end()) it->second.pattern &= ~ctx.gpr[5];
            ctx.set_gpr(2, 0u);
        });
        // callbacks
        reg("ThreadManForUser", 0xE81CAF8Fu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string name = ctx.gpr[4] != 0u ? rt.memory().read_c_string(ctx.gpr[4], 128u) : "cb";
            const std::int32_t uid = g_callbacks.next_uid++;
            g_callbacks.cbs.emplace(uid, Callback{name, ctx.gpr[5], ctx.gpr[6], 0, 0});
            ctx.set_gpr(2, static_cast<std::uint32_t>(uid));
        });
        reg("ThreadManForUser", 0xEDBA5844u, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, g_callbacks.cbs.erase(static_cast<std::int32_t>(ctx.gpr[4])) == 1u ? 0u : 0x80020198u);
        });
        reg("ThreadManForUser", 0x19CFF145u, [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t workarea = ctx.gpr[4];
            if (!rt.memory().contains(workarea, 40u))  { ctx.set_gpr(2, 0x80020198u); return; }
            LwMutexState m{};
            m.workarea = workarea;
            m.attr = ctx.gpr[6];
            m.lock_level = static_cast<std::int32_t>(ctx.gpr[7]);
            m.lock_thread = m.lock_level > 0 ? g_threads.current_uid : 0;
            m.uid = g_lwmux.next_uid++;
            write_lw_workarea(rt, m);
            log_line("[lwmutex] create workarea=" + hex32(workarea) + " uid=" + std::to_string(m.uid) +
                     " attr=" + hex32(m.attr) + " initial=" + std::to_string(m.lock_level));
            g_lwmux.muxes.emplace(workarea, std::move(m));
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0x60107536u, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, g_lwmux.muxes.erase(ctx.gpr[4]) == 1u ? 0u : 0x80020198u);
        });
        reg("Kernel_Library", 0xBEA46419u, [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_lwmux.muxes.find(ctx.gpr[4]);
            if (it == g_lwmux.muxes.end()) {
                log_line("[lwmutex] lock-unknown workarea=" + hex32(ctx.gpr[4]));
                ctx.set_gpr(2, 0x80020198u);
                return;
            }
            const std::uint32_t count = ctx.gpr[5] != 0u ? ctx.gpr[5] : 1u;
            if (lw_try_acquire(rt, it->second, count)) { ctx.set_gpr(2, 0u); return; }
            const std::uint32_t timeout = ctx.gpr[6];
            it->second.waiters.push_back({g_threads.current_uid, count, timeout, wait_context(ctx, 0u)});
            write_lw_workarea(rt, it->second);
            if (auto cur = g_threads.threads.find(g_threads.current_uid); cur != g_threads.threads.end())
                cur->second.state = ThreadState::Waiting;
            (void)activate_next_thread(rt, ctx, "lock-lwmutex");
        });
        reg("Kernel_Library", 0x1FC64E09u, [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_lwmux.muxes.find(ctx.gpr[4]);
            if (it == g_lwmux.muxes.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            const std::uint32_t count = ctx.gpr[5] != 0u ? ctx.gpr[5] : 1u;
            if (lw_try_acquire(rt, it->second, count)) { ctx.set_gpr(2, 0u); return; }
            const std::uint32_t timeout = ctx.gpr[6];
            it->second.waiters.push_back({g_threads.current_uid, count, timeout, wait_context(ctx, 0u)});
            write_lw_workarea(rt, it->second);
            if (auto cur = g_threads.threads.find(g_threads.current_uid); cur != g_threads.threads.end())
                cur->second.state = ThreadState::Waiting;
            (void)activate_next_thread(rt, ctx, "lock-lwmutex-cb");
        });
        reg("Kernel_Library", 0xDC692EE3u, [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_lwmux.muxes.find(ctx.gpr[4]);
            if (it == g_lwmux.muxes.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            const std::uint32_t count = ctx.gpr[5] != 0u ? ctx.gpr[5] : 1u;
            ctx.set_gpr(2, lw_try_acquire(rt, it->second, count) ? 0u : 0x800201A8u);
        });
        reg("Kernel_Library", 0x15B6446Bu, [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_lwmux.muxes.find(ctx.gpr[4]);
            if (it == g_lwmux.muxes.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            LwMutexState &m = it->second;
            if (m.lock_level <= 0 || m.lock_thread != g_threads.current_uid) { ctx.set_gpr(2, 0x800201A8u); return; }
            const std::int32_t count = static_cast<std::int32_t>(ctx.gpr[5] != 0u ? ctx.gpr[5] : 1u);
            m.lock_level -= count;
            if (m.lock_level <= 0) {
                m.lock_level = 0;
                m.lock_thread = 0;
            }
            write_lw_workarea(rt, m);
            lw_wake_waiter(rt, m);
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0xB7D098C6u, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string name = ctx.gpr[4] != 0u ? rt.memory().read_c_string(ctx.gpr[4], 128u) : "mutex";
            const std::uint32_t attr = ctx.gpr[5];
            const std::int32_t count = static_cast<std::int32_t>(ctx.gpr[6]);
            const std::int32_t uid = g_mutexes.next_uid++;
            PlainMutex m{};
            m.name = name;
            m.attr = attr;
            m.count = count;
            m.owner = count > 0 ? g_threads.current_uid : -1;
            g_mutexes.entries.emplace(uid, std::move(m));
            log_line("[mutex] create uid=" + std::to_string(uid) + " name=" + name +
                     " attr=" + hex32(attr) + " count=" + std::to_string(count));
            ctx.set_gpr(2, static_cast<std::uint32_t>(uid));
        });
        reg("ThreadManForUser", 0xB011B11Fu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::int32_t uid = static_cast<std::int32_t>(ctx.gpr[4]);
            auto it = g_mutexes.entries.find(uid);
            if (it == g_mutexes.entries.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            PlainMutex &m = it->second;
            const std::uint32_t requested = ctx.gpr[5] != 0u ? ctx.gpr[5] : 1u;
            if (m.count == 0 || m.owner == g_threads.current_uid) {
                m.owner = g_threads.current_uid;
                m.count += static_cast<std::int32_t>(requested);
                ctx.set_gpr(2, 0u);
                return;
            }
            m.waiters.push_back({g_threads.current_uid, requested, ctx.gpr[6], wait_context(ctx, 0u)});
            if (auto cur = g_threads.threads.find(g_threads.current_uid); cur != g_threads.threads.end())
                cur->second.state = ThreadState::Waiting;
            (void)activate_next_thread(rt, ctx, "lock-mutex");
        });
        reg("ThreadManForUser", 0x6B30100Fu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::int32_t uid = static_cast<std::int32_t>(ctx.gpr[4]);
            auto it = g_mutexes.entries.find(uid);
            if (it == g_mutexes.entries.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            PlainMutex &m = it->second;
            if (m.owner != g_threads.current_uid) { ctx.set_gpr(2, 0x800201A8u); return; }
            const std::int32_t count = static_cast<std::int32_t>(ctx.gpr[5] != 0u ? ctx.gpr[5] : 1u);
            m.count -= count;
            if (m.count <= 0) {
                m.count = 0;
                m.owner = -1;
                if (!m.waiters.empty()) {
                    const LwMutexWaiter w = m.waiters.front();
                    m.waiters.erase(m.waiters.begin());
                    m.owner = w.uid;
                    m.count = static_cast<std::int32_t>(w.lock_count);
                    AllegrexContext resumed = w.ctx;
                    resumed.set_gpr(2, 0u);
                    enqueue_continuation(w.uid, resumed);
                }
            }
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0xF8170FBEu, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, g_mutexes.entries.erase(static_cast<std::int32_t>(ctx.gpr[4])) == 1u ? 0u : 0x80020198u);
        });
        // generic fpl/alarm stubs
        for (auto nid : {0xc07bb470u, 0xed1410e0u, 0x623ae665u, 0x6652B8CAu, 0x7e65b999u}) {
            reg("ThreadManForUser", nid, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        }
        // Kernel_Library interrupt suspend/resume: return previous enable state.
        reg("Kernel_Library", 0x092968F4u, [](Runtime &, AllegrexContext &ctx) {
            const std::uint32_t previous = g_interrupts_suspended ? 0u : 1u;
            g_interrupts_suspended = true;
            ctx.set_gpr(2, previous);
        });
        reg("Kernel_Library", 0x5F10D406u, [](Runtime &, AllegrexContext &ctx) {
            g_interrupts_suspended = (ctx.gpr[4] & 1u) == 0u;
            ctx.set_gpr(2, 0u);
        });


        // ---------- HLE: InterruptManager ----------
        reg("InterruptManager", 0xCA04A2B9u, [](Runtime &, AllegrexContext &ctx) {
            const std::uint32_t key = (ctx.gpr[4] << 8u) | (ctx.gpr[5] & 0xFFu);
            g_subintrs[key] = SubIntr{ctx.gpr[6], ctx.gpr[7], g_subintrs.count(key) ? g_subintrs[key].enabled : false};
            log_line("[intr] register int=" + std::to_string(ctx.gpr[4]) + " sub=" + std::to_string(ctx.gpr[5]) +
                     " handler=" + hex32(ctx.gpr[6]) + " arg=" + hex32(ctx.gpr[7]));
            if (ctx.gpr[4] == 30u) g_vblank_interrupt_armed = true;
            ctx.set_gpr(2, 0u);
        });
        reg("InterruptManager", 0xD61E6961u, [](Runtime &, AllegrexContext &ctx) {
            g_subintrs.erase((ctx.gpr[4] << 8u) | (ctx.gpr[5] & 0xFFu));
            ctx.set_gpr(2, 0u);
        });
        reg("InterruptManager", 0xFB8E22ECu, [](Runtime &, AllegrexContext &ctx) {
            const std::uint32_t key = (ctx.gpr[4] << 8u) | (ctx.gpr[5] & 0xFFu);
            if (auto it = g_subintrs.find(key); it != g_subintrs.end()) it->second.enabled = true;
            log_line("[intr] enable int=" + std::to_string(ctx.gpr[4]) + " sub=" + std::to_string(ctx.gpr[5]));
            ctx.set_gpr(2, 0u);
        });

        // ---------- HLE: IO ----------
        reg("IoFileMgrForUser", 0x109F50BCu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string path = rt.memory().read_c_string(ctx.gpr[4], 512u);
            const int flags = static_cast<int>(ctx.gpr[5]);
            const int mode = static_cast<int>(ctx.gpr[6]);
            if (g_path_log) { g_path_log << "open " << path << "\n"; g_path_log.flush(); }
            log_line("[io] open \"" + path + "\" flags=" + hex32(ctx.gpr[5]) + " mode=" + hex32(ctx.gpr[6]));
            if (!g_vfs_ready) { ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrENODEV)); return; }
            const int vfd = g_vfs.open(path, flags, mode);
            if (vfd < 0) {
                log_line("[io] open FAILED \"" + path + "\" -> " + hex32(static_cast<std::uint32_t>(vfd)));
                ctx.set_gpr(2, static_cast<std::uint32_t>(vfd));
                return;
            }
            const std::int32_t psp_fd = g_psp_io.next_fd++;
            g_psp_io.fds.emplace(psp_fd, vfd);
            ctx.set_gpr(2, static_cast<std::uint32_t>(psp_fd));
        });
        reg("IoFileMgrForUser", 0x810C4BC3u, [](Runtime &, AllegrexContext &ctx) {
            const std::int32_t psp_fd = static_cast<std::int32_t>(ctx.gpr[4]);
            if (const auto it = g_psp_io.fds.find(psp_fd); it != g_psp_io.fds.end()) {
                const int rc = g_vfs.close(it->second);
                g_psp_io.fds.erase(it);
                ctx.set_gpr(2, static_cast<std::uint32_t>(rc));
                return;
            }
            if (const auto it = g_psp_io.dirs.find(psp_fd); it != g_psp_io.dirs.end()) {
                const int rc = g_vfs.dclose(it->second);
                g_psp_io.dirs.erase(it);
                ctx.set_gpr(2, static_cast<std::uint32_t>(rc));
                return;
            }
            ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEBADF));
        });
        reg("IoFileMgrForUser", 0x6A638D83u, [](Runtime &rt, AllegrexContext &ctx) {
            const int vfd = psp_find_vfs_fd(static_cast<std::int32_t>(ctx.gpr[4]));
            if (vfd < 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEBADF)); return; }
            const std::uint32_t dst = ctx.gpr[5];
            const std::uint32_t size = ctx.gpr[6];
            if (size == 0u) { ctx.set_gpr(2, 0u); return; }
            void *ptr = rt.memory().raw_pointer(dst, size);
            if (ptr == nullptr) {
                ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEFAULT));
                return;
            }
            const std::int64_t got = g_vfs.read(vfd, ptr, size);
            if (got < 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(static_cast<std::int32_t>(got))); return; }
            ctx.set_gpr(2, static_cast<std::uint32_t>(got));
        });
        reg("IoFileMgrForUser", 0x42EC03ACu, [](Runtime &rt, AllegrexContext &ctx) {
            const int vfd = psp_find_vfs_fd(static_cast<std::int32_t>(ctx.gpr[4]));
            if (vfd < 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEBADF)); return; }
            const std::uint32_t src = ctx.gpr[5];
            const std::uint32_t size = ctx.gpr[6];
            if (size == 0u) { ctx.set_gpr(2, 0u); return; }
            const std::uint8_t *ptr = rt.memory().raw_pointer(src, size);
            if (ptr == nullptr) {
                ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEFAULT));
                return;
            }
            const std::int64_t wrote = g_vfs.write(vfd, ptr, size);
            if (wrote < 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(static_cast<std::int32_t>(wrote))); return; }
            ctx.set_gpr(2, static_cast<std::uint32_t>(wrote));
        });
        reg("IoFileMgrForUser", 0x27EB27B8u, [](Runtime &rt, AllegrexContext &ctx) {
            const int vfd = psp_find_vfs_fd(static_cast<std::int32_t>(ctx.gpr[4]));
            if (vfd < 0) {
                ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEBADF));
                ctx.set_gpr(3, 0xFFFFFFFFu);
                return;
            }
            const std::uint64_t off_u = (static_cast<std::uint64_t>(ctx.gpr[7]) << 32u) |
                                        static_cast<std::uint64_t>(ctx.gpr[6]);
            const std::int64_t offset = static_cast<std::int64_t>(off_u);
            const int whence = static_cast<int>(ctx.gpr[8]);
            const std::int64_t pos = g_vfs.lseek(vfd, offset, whence);
            log_line("[io] lseek fd=" + std::to_string(static_cast<std::int32_t>(ctx.gpr[4])) +
                     " off=" + std::to_string(offset) + " whence=" + std::to_string(whence) +
                     " -> " + std::to_string(pos) + " ra=" + hex32(ctx.gpr[31]));
            ctx.set_gpr(2, static_cast<std::uint32_t>(static_cast<std::uint64_t>(pos) & 0xFFFFFFFFull));
            ctx.set_gpr(3, static_cast<std::uint32_t>(static_cast<std::uint64_t>(pos) >> 32u));
        });
        reg("IoFileMgrForUser", 0x68963324u, [](Runtime &rt, AllegrexContext &ctx) {
            const int vfd = psp_find_vfs_fd(static_cast<std::int32_t>(ctx.gpr[4]));
            if (vfd < 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEBADF)); return; }
            const std::int32_t offset = static_cast<std::int32_t>(ctx.gpr[5]);
            const int whence = static_cast<int>(ctx.gpr[6]);
            const std::int64_t pos = g_vfs.lseek(vfd, offset, whence);
            ctx.set_gpr(2, static_cast<std::uint32_t>(static_cast<std::uint64_t>(pos) & 0xFFFFFFFFull));
        });
        reg("IoFileMgrForUser", 0xACE946E8u, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string path = rt.memory().read_c_string(ctx.gpr[4], 512u);
            const std::uint32_t stat_addr = ctx.gpr[5];
            if (stat_addr == 0u || !rt.memory().contains(stat_addr, 0x58u)) {
                ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEFAULT));
                return;
            }
            gt::vfs::Stat st{};
            const int rc = g_vfs.getstat(path, &st);
            if (rc != 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(rc)); return; }
            rt.memory().zero(stat_addr, 0x58u);
            psp_store_stat(rt, stat_addr, st);
            ctx.set_gpr(2, 0u);
        });
        reg("IoFileMgrForUser", 0xB29DDF9Cu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string path = rt.memory().read_c_string(ctx.gpr[4], 512u);
            log_line("[io] dopen \"" + path + "\"");
            if (g_path_log) { g_path_log << "dopen " << path << "\n"; g_path_log.flush(); }
            if (!g_vfs_ready) { ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrENODEV)); return; }
            const int vdfd = g_vfs.dopen(path);
            if (vdfd < 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(vdfd)); return; }
            const std::int32_t psp_fd = g_psp_io.next_dir_fd++;
            g_psp_io.dirs.emplace(psp_fd, vdfd);
            ctx.set_gpr(2, static_cast<std::uint32_t>(psp_fd));
        });
        reg("IoFileMgrForUser", 0xE3EB004Cu, [](Runtime &rt, AllegrexContext &ctx) {
            const int vdfd = psp_find_vfs_dir(static_cast<std::int32_t>(ctx.gpr[4]));
            if (vdfd < 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEBADF)); return; }
            const std::uint32_t out = ctx.gpr[5];
            if (out == 0u || !rt.memory().contains(out, 0x160u)) {
                ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEFAULT));
                return;
            }
            gt::vfs::DirEntry entry{};
            const int rc = g_vfs.dread(vdfd, &entry);
            if (rc <= 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(rc)); return; }
            std::vector<std::uint8_t> buf(0x160u, 0u);
            std::memcpy(buf.data(), &entry.d_stat, sizeof(gt::vfs::Stat));
            std::memcpy(buf.data() + 0x58u, entry.d_name, 255u);
            buf[0x58u + 255u] = 0u;
            rt.memory().copy_in(out, buf);
            ctx.set_gpr(2, 1u);
        });
        reg("IoFileMgrForUser", 0xEB092469u, [](Runtime &, AllegrexContext &ctx) {
            const std::int32_t psp_fd = static_cast<std::int32_t>(ctx.gpr[4]);
            const auto it = g_psp_io.dirs.find(psp_fd);
            if (it == g_psp_io.dirs.end()) {
                ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEBADF));
                return;
            }
            const int rc = g_vfs.dclose(it->second);
            g_psp_io.dirs.erase(it);
            ctx.set_gpr(2, static_cast<std::uint32_t>(rc));
        });
        reg("IoFileMgrForUser", 0x54F5FB11u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("IoFileMgrForUser", 0x63632449u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("IoFileMgrForUser", 0xB293727Fu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });

        // ---------- HLE: UMD ----------
        reg("sceUmdUser", 0x46EBB729u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 1u); });
        reg("sceUmdUser", 0xC6183D47u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceUmdUser", 0x6B4A146Cu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0x32u); });
        reg("sceUmdUser", 0x8EF08FCEu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceUmdUser", 0x340B7686u, [](Runtime &rt, AllegrexContext &ctx) {
            if (ctx.gpr[4] != 0u && rt.memory().contains(ctx.gpr[4], 8u)) {
                rt.memory().zero(ctx.gpr[4], 8u);
                rt.memory().store32(ctx.gpr[4] + 4u, 0x10u); // media type 0x10 = game UMD
            }
            ctx.set_gpr(2, 0u);
        });
        reg("sceUmdUser", 0xAEE7404Du, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceUmdUser", 0xBD2BDE07u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceUmdUser", 0x6AF9B50Au, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });

        // ---------- HLE: audio (SAS/audio blocking: yield for the buffer duration) ----------
        static std::uint32_t audio_sample_count = 512u;
        reg("sceAudio", 0x5EC81C55u, [](Runtime &, AllegrexContext &ctx) {
            if (ctx.gpr[5] != 0u) audio_sample_count = ctx.gpr[5];
            ctx.set_gpr(2, 0u);
        });
        reg("sceAudio", 0x01562BA3u, [](Runtime &, AllegrexContext &ctx) {
            if (ctx.gpr[4] != 0u) audio_sample_count = ctx.gpr[4];
            ctx.set_gpr(2, 0u);
        });
        auto audio_blocking = [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint64_t us = (static_cast<std::uint64_t>(audio_sample_count) * 1000000ull) / 44100ull;
            (void)delay_current_thread(rt, ctx, static_cast<std::uint32_t>(us == 0u ? 1u : us));
        };
        reg("sceAudio", 0x2D53F36Eu, audio_blocking);
        reg("sceAudio", 0x136CAF51u, audio_blocking);
        reg("sceAudio", 0x13F592BCu, audio_blocking);
        reg("sceAudio", 0xE2D56B2Du, audio_blocking);
        reg("sceAudio", 0x6FC46853u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceAudio", 0x43196845u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceAudio", 0xB011922Fu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, audio_sample_count); });
        reg("sceAudio", 0x95FD0C2Du, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceAudio", 0xB7E1D8E7u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceAudio", 0xCB2E439Eu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });

        // ---------- HLE: display ----------
        reg("sceDisplay", 0x0E20F177u, [](Runtime &, AllegrexContext &ctx) {
            log_line("[display] SetMode mode=" + hex32(ctx.gpr[4]) + " width=" + std::to_string(ctx.gpr[5]) +
                     " height=" + std::to_string(ctx.gpr[6]));
            ctx.set_gpr(2, 0u);
        });
        reg("sceDisplay", 0x289D82FEu, [](Runtime &, AllegrexContext &ctx) {
            log_line("[display] SetFrameBuf top=" + hex32(ctx.gpr[4]) + " width=" + std::to_string(ctx.gpr[5]) +
                     " sync=" + std::to_string(ctx.gpr[6]));
            ctx.set_gpr(2, 0u);
        });
        auto vblank_wait = [](Runtime &rt, AllegrexContext &ctx) {
            ++g_vblank_count;
            if (g_vblank_count <= 10u)
                log_line("[display] WaitVblank #" + std::to_string(g_vblank_count) + " thread=" +
                         std::to_string(g_threads.current_uid));
            constexpr std::uint64_t kPeriodUs = 16683u;
            const std::uint64_t boundary = (g_virtual_time_us / kPeriodUs + 1u) * kPeriodUs;
            std::uint32_t delay = static_cast<std::uint32_t>(boundary - g_virtual_time_us);
            if (delay == 0u) delay = static_cast<std::uint32_t>(kPeriodUs);
            if (dispatch_vblank_interrupt(rt, ctx, delay)) return;
            (void)delay_current_thread(rt, ctx, delay);
        };
        reg("sceDisplay", 0x36CDFADEu, vblank_wait);
        reg("sceDisplay", 0x46F186C3u, vblank_wait);

        // ---------- HLE: GE ----------
        reg("sceGe_user", 0xE47E40E4u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0x04000000u); });
        reg("sceGe_user", 0x1F6752ADu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 2u * 1024u * 1024u); });
        reg("sceGe_user", 0xA4FC06A4u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceGe_user", 0x05DB22CEu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceGe_user", 0xAB49E76Au, [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t list = ctx.gpr[4];
            const std::uint32_t stall = ctx.gpr[5];
            const std::uint32_t cbid = ctx.gpr[6];
            const std::uint32_t arg = ctx.gpr[7];
            if (!g_first_ge_seen) {
                g_first_ge_seen = true;
                log_line("[ge] FIRST sceGeListEnQueue list=" + hex32(list) + " stall=" + hex32(stall) +
                         " cbid=" + hex32(cbid) + " arg=" + hex32(arg) +
                         " ra=" + hex32(ctx.gpr[31]) +
                         " thread=" + std::to_string(g_threads.current_uid) +
                         " virtual_us=" + std::to_string(g_virtual_time_us));
                if (rt.memory().contains(list, 884u)) {
                    std::ofstream out(g_dump_dir + "/first_ge.bin", std::ios::binary | std::ios::trunc);
                    out.write(reinterpret_cast<const char *>(rt.memory().raw_pointer(list, 884u)), 884);
                    log_line("[ge] dumped 884 bytes of list to " + g_dump_dir + "/first_ge.bin");
                } else {
                    log_line("[ge] list address not in mapped memory for dump");
                }
                if (g_stop_on_first_ge) {
                    rt.stop("first sceGeListEnQueue reached");
                    ctx.set_gpr(2, 1u);
                    return;
                }
            }
            ctx.set_gpr(2, 1u);
        });
        reg("sceGe_user", 0xB287BD61u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceGe_user", 0x03444EB4u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });

        // ---------- HLE: utility/power/rtc/ctrl/misc ----------
        reg("sceUtility", 0x2A2B3DE0u, [](Runtime &rt, AllegrexContext &ctx) {
            // LoadModule: suspend ~25 ms like real kernel (keeps thread scheduling active)
            log_line("[utility] LoadModule id=" + std::to_string(ctx.gpr[4]));
            if (!delay_current_thread(rt, ctx, 25000u)) return;
            ctx.set_gpr(2, 0u);
        });
        reg("sceUtility", 0xE49BFE92u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceUtility", 0x34B78343u, [](Runtime &rt, AllegrexContext &ctx) {
            // GetSystemParamString(id, buf, size)
            const std::uint32_t buf = ctx.gpr[5], size = ctx.gpr[6];
            if (buf != 0u && rt.memory().contains(buf, size)) rt.memory().zero(buf, size);
            ctx.set_gpr(2, 0u);
        });
        reg("sceUtility", 0xA5DA2406u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceUtility", 0x8874DBE0u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 1u); }); // savedata status done?
        reg("sceUtility", 0xD4B95FFBu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceUtility", 0x9790B33Cu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceUtility", 0x50C4CD57u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });

        reg("scePower", 0x04B7766Eu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("scePower", 0xDFA8BAF8u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("scePower", 0xFDB5BFE9u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 222u); });
        reg("scePower", 0xEBD177D6u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });

        // RTC: tick is microseconds since 0001-01-01; anchor at 2009-09-09 + virtual time.
        auto rtc_base_tick = []() -> std::uint64_t {
            // 2009-09-09 00:00:00 UTC in days since 0001-01-01 (1970-01-01 is 719162 days).
            return (719162ull + 14611ull) * 86400000000ull;
        };
        auto rtc_write_date = [](Runtime &rt, std::uint32_t date_addr, std::uint64_t tick) {
            if (date_addr == 0u || !rt.memory().contains(date_addr, 16u)) return;
            const std::uint64_t days_since_0001 = tick / 86400000000ull;
            std::uint64_t rem = tick % 86400000000ull;
            const std::uint64_t microseconds = rem % 1000000ull;
            rem /= 1000000ull;
            const std::uint32_t second = static_cast<std::uint32_t>(rem % 60u);
            rem /= 60u;
            const std::uint32_t minute = static_cast<std::uint32_t>(rem % 60u);
            const std::uint32_t hour = static_cast<std::uint32_t>(rem / 60u);
            // civil_from_days (Hinnant), days since 1970-01-01.
            const std::int64_t z = static_cast<std::int64_t>(days_since_0001) - 719162ll + 719468ll;
            const std::int64_t era = (z >= 0 ? z : z - 146096) / 146097;
            const std::uint32_t doe = static_cast<std::uint32_t>(z - era * 146097);
            const std::uint32_t yoe = (doe - doe / 1460u + doe / 36524u - doe / 146096u) / 365u;
            const std::int64_t y = static_cast<std::int64_t>(yoe) + era * 400;
            const std::uint32_t doy = doe - (365u * yoe + yoe / 4u - yoe / 100u);
            const std::uint32_t mp = (5u * doy + 2u) / 153u;
            const std::uint32_t day = doy - (153u * mp + 2u) / 5u + 1u;
            const std::uint32_t month = mp + (mp < 10u ? 3u : -9u);
            const std::uint32_t year = static_cast<std::uint32_t>(y + (month <= 2u ? 1 : 0));
            rt.memory().store16(date_addr + 0u, static_cast<std::uint16_t>(year));
            rt.memory().store16(date_addr + 2u, static_cast<std::uint16_t>(month));
            rt.memory().store16(date_addr + 4u, static_cast<std::uint16_t>(day));
            rt.memory().store16(date_addr + 6u, static_cast<std::uint16_t>(hour));
            rt.memory().store16(date_addr + 8u, static_cast<std::uint16_t>(minute));
            rt.memory().store16(date_addr + 10u, static_cast<std::uint16_t>(second));
            rt.memory().store32(date_addr + 12u, static_cast<std::uint32_t>(microseconds));
        };
        reg("sceRtc", 0x3F7AD767u, [rtc_base_tick](Runtime &rt, AllegrexContext &ctx) {
            if (ctx.gpr[4] != 0u && rt.memory().contains(ctx.gpr[4], 8u)) {
                const std::uint64_t t = rtc_base_tick() + g_virtual_time_us;
                rt.memory().store32(ctx.gpr[4], static_cast<std::uint32_t>(t));
                rt.memory().store32(ctx.gpr[4] + 4u, static_cast<std::uint32_t>(t >> 32u));
            }
            ctx.set_gpr(2, 0u);
        });
        reg("sceRtc", 0xE7C27D1Bu, [rtc_base_tick, rtc_write_date](Runtime &rt, AllegrexContext &ctx) {
            rtc_write_date(rt, ctx.gpr[4], rtc_base_tick() + g_virtual_time_us);
            ctx.set_gpr(2, 0u);
        });
        reg("sceRtc", 0x34885E0Du, [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t src = ctx.gpr[4], dst = ctx.gpr[5];
            if (src != 0u && dst != 0u && rt.memory().contains(src, 8u) && rt.memory().contains(dst, 8u)) {
                const std::uint64_t t = static_cast<std::uint64_t>(rt.memory().load32(src)) |
                    (static_cast<std::uint64_t>(rt.memory().load32(src + 4u)) << 32u);
                rt.memory().store32(dst, static_cast<std::uint32_t>(t));
                rt.memory().store32(dst + 4u, static_cast<std::uint32_t>(t >> 32u));
            }
            ctx.set_gpr(2, 0u);
        });
        reg("sceRtc", 0x011F03C1u, [rtc_base_tick](Runtime &rt, AllegrexContext &ctx) {
            if (ctx.gpr[4] != 0u && rt.memory().contains(ctx.gpr[4], 8u)) {
                const std::uint64_t t = rtc_base_tick() + g_virtual_time_us;
                rt.memory().store32(ctx.gpr[4], static_cast<std::uint32_t>(t));
                rt.memory().store32(ctx.gpr[4] + 4u, static_cast<std::uint32_t>(t >> 32u));
            }
            ctx.set_gpr(2, 0u);
        });
        reg("sceRtc", 0x7ED29E40u, [rtc_write_date](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t date = ctx.gpr[4], tick_addr = ctx.gpr[5];
            if (tick_addr != 0u && rt.memory().contains(tick_addr, 8u)) {
                const std::uint64_t t = static_cast<std::uint64_t>(rt.memory().load32(tick_addr)) |
                    (static_cast<std::uint64_t>(rt.memory().load32(tick_addr + 4u)) << 32u);
                rtc_write_date(rt, date, t);
            }
            ctx.set_gpr(2, 0u);
        });

        reg("sceCtrl", 0x1F4011E6u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceCtrl", 0x6A2774F3u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceCtrl", 0x1F803938u, [](Runtime &rt, AllegrexContext &ctx) {
            // ReadBufferPositive(pad, count): fill zero, then pace/yield to avoid busy poll
            const std::uint32_t pad = ctx.gpr[4], count = ctx.gpr[5];
            if (pad != 0u && rt.memory().contains(pad, count * 4u)) rt.memory().zero(pad, count * 4u);
            if (!delay_current_thread(rt, ctx, 16683u)) return;
            ctx.set_gpr(2, 0u);
        });

        reg("LoadExecForUser", 0x05572A5Fu, [](Runtime &rt, AllegrexContext &ctx) {
            log_line("[loadexec] ExitGame requested");
            rt.stop("sceKernelExitGame requested");
            ctx.set_gpr(2, 0u);
        });
        reg("LoadExecForUser", 0x4AC57943u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("ModuleMgrForUser", 0x977DE386u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("ModuleMgrForUser", 0x50F0C1ECu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("ModuleMgrForUser", 0xD1FF982Au, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("ModuleMgrForUser", 0x2E0911AAu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("ModuleMgrForUser", 0xF0A26395u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0x112u); });
        reg("ModuleMgrForUser", 0xD8B73127u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0x112u); });
        reg("ModuleMgrForUser", 0x644395E2u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("ModuleMgrForUser", 0x748CBED9u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("ModuleMgrForUser", 0x8F2DF740u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });

        for (auto nid : {0x79D1C3FAu, 0xB435DEC5u, 0xBFA98062u, 0x34B9FA9Eu, 0x3EE30821u}) {
            reg("UtilsForUser", nid, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        }
        reg("sceImpose", 0x36AA6E91u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceSuspendForUser", 0x090CCB3Fu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });

        // starvation hook: clock + preemption
        psprecomp::set_runtime_starvation_hook(nullptr, 256u);
        // Pre-dispatch hook for wall clock and virtual time ticks.
        // Must be a plain function pointer; use a global runtime pointer via static.
        static Runtime *g_rt = &rt;
        (void)g_rt;
        psprecomp::set_runtime_post_dispatch_hook(
            [](Runtime &runtime, AllegrexContext &ctx, std::uint32_t, std::int32_t) {
                (void)ctx;
                ++g_dispatch_count;
                g_virtual_time_us += 10u;
                if ((g_dispatch_count & 0x3FFu) == 0u) {
                    promote_expired_delays();
                    if (g_wall_limit > 0.0) {
                        const double elapsed = std::chrono::duration<double>(
                            std::chrono::steady_clock::now() - g_wall_start).count();
                        if (elapsed >= g_wall_limit)
                            runtime.stop("wall-clock limit reached at " + hex32(runtime.cpu().pc));
                    }
                }
                // preempt if a higher-priority thread is ready
                const auto cur = g_threads.threads.find(g_threads.current_uid);
                if (cur == g_threads.threads.end() || cur->second.state != ThreadState::Running) return;
                const auto best = best_ready();
                if (best == g_threads.continuations.end()) return;
                if (thread_priority(best->uid) < thread_priority(g_threads.current_uid)) {
                    AllegrexContext saved = ctx;
                    enqueue_continuation(g_threads.current_uid, saved);
                    (void)activate_next_thread(runtime, ctx, "preempt");
                }
            });

        g_wall_start = std::chrono::steady_clock::now();

        // PSP loader invokes module_start(argc/len, argp) with a 33-byte
        // command-line string block ending in NUL (PPSSPP: len=33,
        // argp=0x09fffed0; disc0:/PSP_GAME/SYSDIR/EBOOT.BIN is 32 chars + NUL).
        const std::string module_arg_string = "disc0:/PSP_GAME/SYSDIR/EBOOT.BIN";
        const std::uint32_t module_argp = 0x09FFFED0u;
        if (!rt.memory().contains(module_argp, module_arg_string.size() + 1u))
            throw psprecomp::Error("module_start argument block outside user RAM");
        rt.memory().copy_in(module_argp,
            std::span<const std::uint8_t>(reinterpret_cast<const std::uint8_t *>(module_arg_string.data()),
                                          module_arg_string.size() + 1u));
        rt.cpu().set_gpr(28, module->gp);
        rt.cpu().set_gpr(26, main_thread.kernel_context);
        rt.cpu().set_gpr(29, main_thread.kernel_context);
        rt.cpu().set_gpr(31, 0u);
        rt.cpu().set_gpr(4, static_cast<std::uint32_t>(module_arg_string.size() + 1u));
        rt.cpu().set_gpr(5, module_argp);

        const std::uint32_t entry = elf.runtime_entry(psprecomp::kDefaultPspUserLoadBase);
        log_line("[boot] running from entry " + hex32(entry));
        if (g_trace) g_trace->state("entry", entry, g_virtual_time_us, g_threads.current_uid, "module_start");
        rt.run(entry, max_dispatches);
        rt.report_hle_histogram(40);
        log_line("[boot] stopped: " + rt.stop_reason());
        std::cout << "stop_reason: " << rt.stop_reason() << "\n";
        return g_first_ge_seen ? 0 : 2;
    } catch (const std::exception &ex) {
        log_line(std::string("[error] ") + ex.what());
        std::cerr << "gt_headless error: " << ex.what() << "\n";
        return 1;
    }
}
