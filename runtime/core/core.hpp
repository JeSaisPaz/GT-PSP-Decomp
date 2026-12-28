#pragma once
// Headless GT (PSP) host for the lcs-recomp runtime.
// Minimal cooperative kernel/IO/GE front-end to reach the first sceGeListEnqueue.
#include "psprecomp/common.hpp"
#include "psprecomp/elf32.hpp"
#include "psprecomp/runtime.hpp"
#include "gt_trace.hpp"
#include "hle/pcm.hpp"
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
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <utility>
#include <unordered_set>
#include <vector>

namespace psprecomp {
void register_generated_functions(Runtime &runtime);
}
namespace gt::ge {
class GeEngine;
}

using psprecomp::AllegrexContext;
using psprecomp::Runtime;

namespace gt::core {

// ---------- logging ----------
inline std::ofstream g_log;
inline std::unique_ptr<gt::trace::Writer> g_trace;
inline std::unordered_map<std::string, std::string> g_import_name_map;
inline std::string g_trace_path;
inline std::uint64_t g_trace_max_calls = 0;
inline bool g_trace_stop_after_first_reads = false;

inline bool g_trace_first_ge = false;
inline std::uint64_t g_call_index = 0;
inline std::set<std::string> g_seen_unimplemented;
inline bool g_stop_on_first_ge = true;
inline std::string g_dump_dir = "work/recomp/logs";

inline void log_line(const std::string &text) {
    if (g_log) { g_log << text << "\n"; g_log.flush(); }
}

inline std::string hex32(std::uint32_t v) {
    std::ostringstream s;
    s << "0x" << std::hex << std::setw(8) << std::setfill('0') << v;
    return s.str();
}

inline std::string import_display_name(const std::string &lib, std::uint32_t nid) {
    const auto key = lib + "|" + hex32(nid);
    const auto it = g_import_name_map.find(key);
    if (it != g_import_name_map.end()) return it->second;
    return lib + "_" + hex32(nid);
}


// ---------- kernel object UIDs ----------
// PSP/PPSSPP use one strictly-increasing UID pool: slot + 0x100, first slot 0x10.
inline std::uint32_t g_next_kernel_uid = 0x110u;
inline std::uint32_t g_module_uid = 0u;
inline std::uint32_t g_root_thread_uid = 0u;
inline std::uint32_t alloc_kernel_uid() { return g_next_kernel_uid++; }


// ---------- scheduler ----------
struct PendingTraceCall {
    std::string lib;
    std::uint32_t nid{};
    std::string name;
    std::uint32_t args[4]{};
    bool deferred{};
};
// Nested deferred HLE callbacks (e.g. a guest ringbuffer callback that blocks
// on I/O) need one pending call per nesting level, not one per thread: each
// inner call completes before the outer deferred call is logged.
inline std::unordered_map<std::int32_t, std::vector<PendingTraceCall>> g_pending_trace_calls;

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
    std::uint64_t delay_until_ns{};
    std::uint64_t delay_sequence{};
    AllegrexContext suspended{};
};

struct Continuation {
    std::int32_t uid{};
    AllegrexContext context{};
    std::uint64_t ready_sequence{};
    bool front{};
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

inline ThreadTable g_threads;
inline bool g_interrupts_suspended = false;
// Guest time in nanoseconds: PSP system/RTC clocks tick at 1 MHz (1 us) and the
// measured vblank period is 16683.329 us (note 12).
inline std::uint64_t g_virtual_time_ns = 0;
// What the game does costs none of it: while the host loads our scripts into it (pc_natives_native.cpp menu_key).
inline bool g_clock_stands = false;
inline constexpr std::uint64_t kDisplayVblankPeriodNs = 16683329ull;
// PPSSPP reference trace vblank phase: boundaries at 11904 us + k*16683.329 us.
inline std::uint64_t g_next_vblank_ns = 11904000ull;
inline std::uint64_t g_vblank_count = 0;

// Kernel pseudo-thread UIDs seeded at boot (idle0, idle1, module, root).
inline std::uint32_t g_idle0_uid = 0x110u;
inline std::uint32_t g_idle1_uid = 0x111u;

// Kernel alarm objects (sceKernelSetAlarm): periodic guest handlers run on the
// idle0 thread identity at virtual-time boundaries.
struct AlarmEntry {
    std::uint32_t uid{};
    std::uint32_t handler{};
    std::uint32_t common{};
    std::uint64_t interval_ns{};
    std::uint64_t next_ns{};
};
inline std::map<std::uint32_t, AlarmEntry> g_alarms;
inline std::uint64_t next_alarm_ns() {
    std::uint64_t next = UINT64_MAX;
    for (const auto &[uid, alarm] : g_alarms) {
        (void)uid;
        next = std::min(next, alarm.next_ns);
    }
    return next;
}

// Display framebuffer selected by sceDisplaySetFrameBuf (used by the pacer
// and gt_play's present hook).
inline std::uint32_t g_display_fb_top = 0u;
inline std::uint32_t g_display_fb_stride = 0u;
inline std::uint32_t g_display_width = 480u;
inline std::uint32_t g_display_height = 272u;
inline bool g_display_fb_valid = false;
inline std::uint32_t g_ctrl_buttons = 0u;
inline std::uint8_t g_ctrl_lx = 128u;
inline std::uint8_t g_ctrl_ly = 128u;
inline std::uint8_t g_ctrl_accel = 0u;  // the pedals, 0..255; the PSP has none
inline std::uint8_t g_ctrl_brake = 0u;
// The pedals as they were when the game last read its pad (mod/pc_natives.hpp gives them to the race).
inline std::uint8_t g_pad_accel = 0u;
inline std::uint8_t g_pad_brake = 0u;
// For the mods, where there is a window: whether a key of the PC is down, which the game does not use itself; and rumble.
inline std::function<bool(const std::string &)> g_key_hook;
inline std::function<bool(float strength, std::uint32_t ms)> g_rumble_hook;
struct ScriptedInput {
    std::uint64_t start_us = 0;
    std::uint64_t end_us = 0;
    std::uint32_t buttons = 0;
    std::int16_t lx = -1, ly = -1; // analog 0..255, -1 = leave the stick alone
    std::int16_t accel = -1, brake = -1; // likewise, for the pedals
    bool idle() const { return buttons == 0u && lx < 0 && ly < 0 && accel < 0 && brake < 0; }
};
inline std::vector<ScriptedInput> g_scripted_inputs;
inline constexpr std::pair<std::string_view, std::uint32_t> kPadButtons[] = {
    {"select", 0x000001u}, {"start", 0x000008u},  {"up", 0x000010u},     {"right", 0x000020u},
    {"down", 0x000040u},   {"left", 0x000080u},   {"L", 0x000100u},      {"R", 0x000200u},
    {"l", 0x000100u},      {"r", 0x000200u},      {"triangle", 0x001000u}, {"circle", 0x002000u},
    {"cross", 0x004000u},  {"square", 0x008000u}, {"home", 0x010000u},
};
// "cross left lx=40 ly=128 accel=128 brake=0"
inline ScriptedInput parse_pad(const std::string &spec) {
    ScriptedInput e{};
    std::istringstream is(spec);
    std::string tok;
    while (is >> tok) {
        const auto analog = [&](std::string_view name, std::int16_t &value) {
            if (!tok.starts_with(name)) return false;
            value = static_cast<std::int16_t>(std::clamp(std::atoi(tok.c_str() + name.size()), 0, 255));
            return true;
        };
        if (analog("lx=", e.lx) || analog("ly=", e.ly) || analog("accel=", e.accel) || analog("brake=", e.brake)) continue;
        for (const auto &[name, bit] : kPadButtons)
            if (tok == name) e.buttons |= bit;
    }
    return e;
}
inline std::string format_pad(const ScriptedInput &e) {
    std::string out;
    std::uint32_t left = e.buttons;
    for (const auto &[name, bit] : kPadButtons)
        if (left & bit) { out += ' '; out += name; left &= ~bit; }
    if (e.lx >= 0) out += " lx=" + std::to_string(e.lx);
    if (e.ly >= 0) out += " ly=" + std::to_string(e.ly);
    if (e.accel >= 0) out += " accel=" + std::to_string(e.accel);
    if (e.brake >= 0) out += " brake=" + std::to_string(e.brake);
    return out;
}
// Pad state at now_us: scripted buttons are added to the live ones, scripted analog replaces the stick and the pedals.
inline void apply_scripted_input(std::uint64_t now_us, std::uint32_t &buttons, std::uint8_t &lx, std::uint8_t &ly,
                                 std::uint8_t &accel, std::uint8_t &brake) {
    for (const auto &e : g_scripted_inputs) {
        if (now_us < e.start_us || now_us >= e.end_us) continue;
        buttons |= e.buttons;
        if (e.lx >= 0) lx = static_cast<std::uint8_t>(e.lx);
        if (e.ly >= 0) ly = static_cast<std::uint8_t>(e.ly);
        if (e.accel >= 0) accel = static_cast<std::uint8_t>(e.accel);
        if (e.brake >= 0) brake = static_cast<std::uint8_t>(e.brake);
    }
}
// Lines: <start_us> <end_us> <buttons> [lx=N] [ly=N] [accel=N] [brake=N], '#' comments.
inline bool load_scripted_inputs(const std::string &path) {
    std::ifstream f(path);
    if (!f) return false;
    std::string line;
    while (std::getline(f, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        const auto hash = line.find('#');
        if (hash != std::string::npos) line.erase(hash);
        std::istringstream is(line);
        std::uint64_t start = 0, end = 0;
        if (!(is >> start >> end)) continue;
        std::string spec;
        std::getline(is, spec);
        ScriptedInput e = parse_pad(spec);
        e.start_us = start;
        e.end_us = end;
        if (!e.idle() && end > start) g_scripted_inputs.push_back(e);
    }
    return true;
}

// Wall-clock anchored vblank pacer (Decisions § Timing rule):
//   fast PC: sleep until the boundary's wall-clock deadline;
//   slow PC: process every vblank in order but skip display rasterisation and presentation for late frames
//            (render-to-texture still runs), at most every other one, and only catch up to 100 ms:
//            a PC that stays too slow runs the game slower instead of showing nothing.
inline bool g_wall_pacing_enabled = false;
inline std::chrono::steady_clock::time_point g_wall_anchor;
inline std::uint64_t g_wall_anchor_virtual_ns = 0;
inline bool g_pacer_skip_display = false;
inline std::uint64_t g_pacer_vblanks = 0;
inline std::uint64_t g_pacer_skipped = 0;
// How the window sleeps until the next frame. The standard library rounds up to whole milliseconds on Windows,
// which made a fifth of the frames late.
inline std::function<void(std::chrono::nanoseconds)> g_pacer_sleep_hook;
inline std::function<void(bool skip)> g_pacer_skip_hook;
inline std::function<void()> g_pacer_present_hook;
inline std::function<void(std::uint32_t top)> g_display_target_hook;
inline std::string g_stop_request;  // why the runtime is to stop at the next picture
// The game is done with the picture at `top`, which it shows next.
inline std::function<void(std::uint32_t top, std::uint32_t stride)> g_frame_done_hook;
// Host playback of what the game outputs: interleaved S16 stereo at 44.1 kHz, already at the call's volume.
inline std::function<void(const std::int16_t *samples, std::uint32_t frames)> g_audio_output_hook;
// Mods' own sounds are added to the game's before it is played (runtime/mod/api/host_sound.cpp).
inline std::function<void(std::int16_t *samples, std::uint32_t frames)> g_audio_mix_hook;
// Mods' sounds in place of the game's (runtime/mod/replace.cpp). A sound of the game's bank begins, with its sample
// and the voice's volume (0x1000 = 1): true leaves the game's unheard.
inline std::function<bool(const std::uint8_t *sample, std::uint32_t size, std::int32_t left, std::int32_t right)> g_sample_hook;
// A piece of music is opened, with the first `size` bytes of its file: what to play in its place, or null.
inline std::function<std::unique_ptr<gt::hle::Pcm>(const std::uint8_t *file, std::uint32_t size)> g_music_hook;
// Opens a folder of the player's in the system's file manager; set where there is a window.
inline bool (*g_open_url)(const char *url) = nullptr;
// Writes what mods keep (runtime/mod/save_store.hpp): after the game has saved, and at the program's end.
inline std::function<void()> g_mod_data_flush;
// The game writes its career (GAME.DAT): called with its bytes before, and after with whether it is on the disk.
inline std::function<void(std::string_view bytes)> g_career_saving;
inline std::function<void(bool written)> g_career_saved;
// The game has read its career from the disk.
inline std::function<void()> g_career_loaded;

inline std::uint64_t virtual_time_us() { return g_virtual_time_ns / 1000ull; }

// Guest time charged per dispatch and per import call. A constant, not host time: guest time belongs to the
// PSP, so the speed of the PC must not change it, and a scripted run repeats exactly. Long guest loops are
// charged by scheduler_starvation_hook.
inline constexpr std::uint64_t kDispatchChargeNs = 500;
inline constexpr std::uint64_t kImportChargeNs = 200;

inline void enable_wall_clock_pacing() {
    g_wall_anchor = std::chrono::steady_clock::now();
    g_wall_anchor_virtual_ns = g_virtual_time_ns;
    g_wall_pacing_enabled = true;
    g_pacer_vblanks = 0;
    g_pacer_skipped = 0;
    g_pacer_skip_display = false;
}

// Runs the pacer for one guest vblank boundary: sleeps when early, marks late
// frames for the display-skip signal, and presents at most once per vblank.
inline void pace_vblank_boundary(std::uint64_t boundary_ns) {
    bool late = false;
    if (g_wall_pacing_enabled) {
        const std::uint64_t delta = boundary_ns > g_wall_anchor_virtual_ns
                                        ? boundary_ns - g_wall_anchor_virtual_ns
                                        : 0ull;
        const auto deadline = g_wall_anchor + std::chrono::nanoseconds(delta);
        auto now = std::chrono::steady_clock::now();
        if (now < deadline) {
            if (g_pacer_sleep_hook) g_pacer_sleep_hook(deadline - now);
            else std::this_thread::sleep_until(deadline);
            now = std::chrono::steady_clock::now();
        }
        // Allow 1 ms scheduler jitter before treating the frame as late.
        late = !g_pacer_skip_display && now > deadline + std::chrono::milliseconds(1);
        if (now > deadline + std::chrono::milliseconds(100)) g_wall_anchor += now - deadline;
    }
    g_pacer_skip_display = late;
    ++g_pacer_vblanks;
    if (late) ++g_pacer_skipped;
    if (g_pacer_skip_hook) g_pacer_skip_hook(late);
    if (g_pacer_present_hook) g_pacer_present_hook();
}

// Defined after the interrupt/sub-interrupt tables: runs enabled vblank
// sub-interrupt handlers once for the boundary at the current time.
inline void process_vblank_boundary(Runtime &rt, AllegrexContext *ctx);

inline std::string current_thread_name() {
    if (static_cast<std::uint32_t>(g_threads.current_uid) == g_idle0_uid) return "idle0";
    if (static_cast<std::uint32_t>(g_threads.current_uid) == g_idle1_uid) return "idle1";
    auto it = g_threads.threads.find(g_threads.current_uid);
    return it != g_threads.threads.end() ? it->second.name : std::string("module_start");
}
inline std::uint64_t g_dispatch_count = 0;
inline std::chrono::steady_clock::time_point g_wall_start;
inline double g_wall_limit = 0;

inline std::uint32_t thread_priority(std::int32_t uid) {
    auto it = g_threads.threads.find(uid);
    return it == g_threads.threads.end() ? 0xFFFFFFFFu : it->second.priority;
}

inline void flush_pending_trace_call(std::int32_t uid, std::uint32_t ret) {
    if (!g_trace) return;
    auto it = g_pending_trace_calls.find(uid);
    if (it == g_pending_trace_calls.end() || it->second.empty()) return;
    const PendingTraceCall p = std::move(it->second.back());
    it->second.pop_back();
    if (it->second.empty()) g_pending_trace_calls.erase(it);
    const auto tit = g_threads.threads.find(uid);
    const std::string tname = tit != g_threads.threads.end() ? tit->second.name : std::string();
    g_trace->call(p.lib, p.nid, p.name, p.args, ret, uid, tname, virtual_time_us());
}

inline void enqueue_continuation(std::int32_t uid, const AllegrexContext &ctx) {
    auto it = g_threads.threads.find(uid);
    if (it == g_threads.threads.end()) return;
    it->second.state = ThreadState::Ready;
    g_threads.continuations.push_back({uid, ctx, g_threads.next_ready_sequence++, false});
}

// PPSSPP: a preempted RUNNING thread goes to the FRONT of its priority queue,
// while a thread becoming ready goes to the BACK.
inline void enqueue_front_continuation(std::int32_t uid, const AllegrexContext &ctx) {
    auto it = g_threads.threads.find(uid);
    if (it == g_threads.threads.end()) return;
    it->second.state = ThreadState::Ready;
    g_threads.continuations.push_back({uid, ctx, g_threads.next_ready_sequence++, true});
}

inline auto best_ready() {
    return std::min_element(g_threads.continuations.begin(), g_threads.continuations.end(),
        [](const Continuation &a, const Continuation &b) {
            const auto pa = thread_priority(a.uid);
            const auto pb = thread_priority(b.uid);
            if (pa != pb) return pa < pb;
            if (a.front != b.front) return a.front;
            return a.ready_sequence < b.ready_sequence;
        });
}

// No delayed thread is due before this time (it may be early when a sleeper was woken by something else).
inline std::uint64_t g_next_wake_ns = 0;

inline void delay_until(ThreadRecord &t, std::uint64_t ns) {
    t.state = ThreadState::Delayed;
    t.delay_until_ns = ns;
    t.delay_sequence = g_threads.next_delay_sequence++;
    g_next_wake_ns = std::min(g_next_wake_ns, ns);
}

inline void promote_expired_delays() {
    if (g_virtual_time_ns < g_next_wake_ns) return;
    g_next_wake_ns = UINT64_MAX;
    // Earliest first, then in the order they went to sleep: the table's own order depends on the C++ library.
    static std::vector<std::pair<const std::int32_t, ThreadRecord> *> due;
    due.clear();
    for (auto &entry : g_threads.threads) {
        const ThreadRecord &t = entry.second;
        if (t.state != ThreadState::Delayed) continue;
        if (t.delay_until_ns <= g_virtual_time_ns) due.push_back(&entry);
        else g_next_wake_ns = std::min(g_next_wake_ns, t.delay_until_ns);
    }
    std::sort(due.begin(), due.end(), [](const auto *a, const auto *b) {
        return std::pair{a->second.delay_until_ns, a->second.delay_sequence} <
               std::pair{b->second.delay_until_ns, b->second.delay_sequence};
    });
    for (const auto *t : due) enqueue_continuation(t->first, t->second.suspended);
}

inline void fire_due_alarms(Runtime &rt);

// Advance guest time to target_ns without skipping vblank or alarm events:
// each crossed vblank increments vcount and dispatches its sub-interrupt
// handlers; due kernel alarm callbacks run on the idle0 identity.
inline void advance_time_to(Runtime &rt, std::uint64_t target_ns, AllegrexContext *ctx) {
    if (target_ns <= g_virtual_time_ns) return;
    while (!rt.stopped()) {
        const std::uint64_t next_event = std::min(g_next_vblank_ns, next_alarm_ns());
        if (next_event > target_ns) break;
        g_virtual_time_ns = next_event;
        if (g_next_vblank_ns == next_event) {
            ++g_vblank_count;
            pace_vblank_boundary(g_virtual_time_ns);
            process_vblank_boundary(rt, ctx);
            g_next_vblank_ns += kDisplayVblankPeriodNs;
        }
        fire_due_alarms(rt);
    }
    if (g_virtual_time_ns < target_ns) g_virtual_time_ns = target_ns;
}

inline bool activate_next_thread(Runtime &rt, AllegrexContext &ctx, const char *reason) {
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
            if (t.state == ThreadState::Delayed) earliest = std::min(earliest, t.delay_until_ns);
        }
        if (earliest != UINT64_MAX) {
            advance_time_to(rt, earliest, &ctx);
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
    // Inner blocking calls inside a deferred callback complete here; the
    // outer deferred call record stays pending until start_hle_deferred
    // finishes it (its entry carries deferred=true).
    auto pit = g_pending_trace_calls.find(chosen.uid);
    if (pit != g_pending_trace_calls.end()) {
        while (!pit->second.empty() && !pit->second.back().deferred) {
            flush_pending_trace_call(chosen.uid, ctx.gpr[2]);
            pit = g_pending_trace_calls.find(chosen.uid);
            if (pit == g_pending_trace_calls.end()) break;
        }
    }
    return true;
}

// PPSSPP __KernelNextThread/__KernelReSchedule: a RUNNING thread is replaced
// only by a strictly better-priority ready thread; the preempted thread goes
// to the front of its priority queue. No switch while interrupts are suspended
// (the request is dropped; CpuResumeIntr(1)/the next syscall asks again).
inline bool preempt_current_if_better(Runtime &rt, AllegrexContext &ctx, const char *reason) {
    if (g_interrupts_suspended || g_threads.continuations.empty()) return false;
    auto cur = g_threads.threads.find(g_threads.current_uid);
    if (cur == g_threads.threads.end() || cur->second.state != ThreadState::Running) return false;
    const auto best = best_ready();
    if (best == g_threads.continuations.end()) return false;
    const std::uint32_t cur_prio = cur->second.priority;
    if (thread_priority(best->uid) >= cur_prio) return false;
    const std::int32_t caller = g_threads.current_uid;
    AllegrexContext saved = ctx;
    saved.pc = ctx.gpr[31];
    enqueue_front_continuation(caller, saved);
    (void)activate_next_thread(rt, ctx, reason);
    return true;
}

// Same strict-better-priority preemption at a non-syscall boundary (outer
// dispatch / generated loop back-edge); ctx.pc must already be the guest
// resume PC of the running thread.
inline bool preempt_running_if_better(Runtime &rt, AllegrexContext &ctx, const char *reason) {
    if (g_interrupts_suspended || g_threads.continuations.empty()) return false;
    auto cur = g_threads.threads.find(g_threads.current_uid);
    if (cur == g_threads.threads.end() || cur->second.state != ThreadState::Running) return false;
    const auto best = best_ready();
    if (best == g_threads.continuations.end()) return false;
    if (thread_priority(best->uid) >= cur->second.priority) return false;
    AllegrexContext saved = ctx;
    enqueue_front_continuation(g_threads.current_uid, saved);
    (void)activate_next_thread(rt, ctx, reason);
    return true;
}

// Runtime starvation hook (registered with set_runtime_starvation_hook, interval
// 2048): charges ~55 ns per loop back-edge / dispatch (~112.64 us per call) so
// vblank boundaries and kernel alarms fire inside tight guest loops, then
// switches to a strictly better-priority ready thread.
inline void scheduler_starvation_hook(Runtime &rt, AllegrexContext &ctx) {
    if (rt.stopped()) return;
    advance_time_to(rt, g_virtual_time_ns + 112640ull, &ctx);
    promote_expired_delays();
    (void)preempt_running_if_better(rt, ctx, "loop-edge");
}

// After every dispatch: charge its guest time, wake what is due, then let a strictly better ready thread run
// (never while interrupts are suspended).
inline void charge_and_preempt(Runtime &rt, AllegrexContext &ctx, std::uint64_t charge_ns) {
    ++g_dispatch_count;
    advance_time_to(rt, g_virtual_time_ns + charge_ns, &ctx);
    promote_expired_delays();
    if ((g_dispatch_count & 0x3FFu) == 0u && g_wall_limit > 0.0 &&
        std::chrono::duration<double>(std::chrono::steady_clock::now() - g_wall_start).count() >= g_wall_limit)
        rt.stop("wall-clock limit reached at " + hex32(rt.cpu().pc));
    (void)preempt_running_if_better(rt, ctx, "preempt");
}

// Post-dispatch hook of the recompiled build.
inline void post_dispatch_hook(Runtime &rt, AllegrexContext &ctx, std::uint32_t before, std::int32_t) {
    const bool import_stub = before >= 0x08C7A7F8u && before <= 0x08C7B238u;
    charge_and_preempt(rt, ctx, import_stub ? kImportChargeNs : kDispatchChargeNs);
}

inline AllegrexContext wait_context(const AllegrexContext &ctx, std::uint32_t retval = 0u) {
    AllegrexContext saved = ctx;
    saved.set_gpr(2, retval);
    saved.pc = ctx.gpr[31];
    return saved;
}

inline bool delay_current_thread_ns(Runtime &rt, AllegrexContext &ctx, std::uint64_t ns,
                                    std::uint32_t retval = 0u) {
    auto it = g_threads.threads.find(g_threads.current_uid);
    if (it == g_threads.threads.end()) { ctx.set_gpr(2, 0x80020198u); return false; }
    ThreadRecord &t = it->second;
    t.suspended = wait_context(ctx, retval);
    delay_until(t, g_virtual_time_ns + ns);
    if (!activate_next_thread(rt, ctx, "delay")) return false;
    return true;
}

inline bool delay_current_thread(Runtime &rt, AllegrexContext &ctx, std::uint32_t us,
                                 std::uint32_t retval = 0u) {
    return delay_current_thread_ns(rt, ctx, static_cast<std::uint64_t>(us) * 1000ull, retval);
}

// Blocks the calling thread until the start of the next vblank boundary.
inline bool wait_for_next_vblank(Runtime &rt, AllegrexContext &ctx) {
    if (g_next_vblank_ns <= g_virtual_time_ns) return true;
    return delay_current_thread_ns(rt, ctx, g_next_vblank_ns - g_virtual_time_ns);
}

inline void complete_current_thread(Runtime &rt, AllegrexContext &ctx) {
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

inline bool allocate_thread_stack(std::uint32_t stack_size, std::uint32_t &bottom, std::uint32_t &top);

inline void psp_thread_return(Runtime &rt, AllegrexContext &ctx) { complete_current_thread(rt, ctx); }

// ---------- user memory allocator ----------
// PPSSPP v2.0 BlockAllocator behaviour (no guest-visible heap header).
// userMemory = [0x08800000, user end); usersystemlib owns [0x08800000, 0x08804000).
inline std::uint32_t g_user_mem_end = 0x0A000000u;
inline std::vector<std::pair<std::uint32_t, std::uint32_t>> g_user_free;

inline std::uint32_t align_up_pow2(std::uint32_t v, std::uint32_t a) {
    if (a == 0u) return v;
    return (v + a - 1u) & ~(a - 1u);
}
inline std::uint32_t align_down_pow2(std::uint32_t v, std::uint32_t a) {
    if (a == 0u) return v;
    return v & ~(a - 1u);
}

inline void user_mem_add_free(std::uint32_t start, std::uint32_t end) {
    if (end <= start) return;
    g_user_free.emplace_back(start, end);
    std::sort(g_user_free.begin(), g_user_free.end());
    std::vector<std::pair<std::uint32_t, std::uint32_t>> merged;
    for (const auto &r : g_user_free) {
        if (!merged.empty() && r.first <= merged.back().second)
            merged.back().second = std::max(merged.back().second, r.second);
        else
            merged.push_back(r);
    }
    g_user_free = std::move(merged);
}

inline void user_mem_reserve(std::uint32_t start, std::uint32_t end) {
    std::vector<std::pair<std::uint32_t, std::uint32_t>> next;
    for (const auto &r : g_user_free) {
        if (r.second <= start || r.first >= end) {
            next.push_back(r);
            continue;
        }
        if (r.first < start) next.emplace_back(r.first, start);
        if (r.second > end) next.emplace_back(end, r.second);
    }
    g_user_free = std::move(next);
}

// Host RAM above the PSP's [end, ram_end) serves only what no longer fits below `end`, such as the
// Options page over a race, and does not count as free: with room below, every address is the PSP's.
inline void user_mem_init(std::uint32_t base, std::uint32_t end, std::uint32_t ram_end) {
    g_user_free.clear();
    g_user_free.emplace_back(base + 0x4000u, end);
    // The last MiB stays empty: the GE reads a texture up to sides of powers of two, at most 512x512x4 bytes, and one
    // that would go past the end of RAM is not drawn at all. On the PSP the end is a thread's stack.
    constexpr std::uint32_t kReadPast = 0x100000u;
    // A gap, so that the two never merge.
    if (ram_end > end + kReadPast) g_user_free.emplace_back(end + 0x100u, ram_end - kReadPast);
    g_user_mem_end = end;
}

inline std::uint32_t user_mem_alloc_at(std::uint32_t address, std::uint32_t size) {
    if (size == 0u) return 0u;
    const std::uint32_t start = align_down_pow2(address, 16u);
    const std::uint32_t total = align_up_pow2(size + (address - start), 16u);
    for (std::size_t i = 0; i < g_user_free.size(); ++i) {
        const std::uint32_t bstart = g_user_free[i].first;
        const std::uint32_t bend = g_user_free[i].second;
        if (start < bstart || start + total > bend) continue;
        g_user_free.erase(g_user_free.begin() + static_cast<std::ptrdiff_t>(i));
        if (start > bstart) user_mem_add_free(bstart, start);
        if (start + total < bend) user_mem_add_free(start + total, bend);
        return start;
    }
    return 0u;
}

// `above`: with the room above the PSP's memory, which allocations get when that is full. The game is never told of it.
inline std::uint32_t user_mem_free_bytes(bool above = false) {
    std::uint32_t total = 0u;
    for (const auto &r : g_user_free)
        if (above || r.first < g_user_mem_end) total += r.second - r.first;
    return total;
}

struct PartitionBlock { std::string name; std::uint32_t address; std::uint32_t size; };
struct PartitionTable { std::unordered_map<std::int32_t, PartitionBlock> blocks; };
inline PartitionTable g_partitions;
inline std::unordered_map<std::uint32_t, std::uint32_t> g_utility_module_blocks;
inline std::vector<std::pair<std::uint32_t, std::uint32_t>> g_net_blocks;
inline bool g_net_inited = false;

struct MemoryBlock { std::uint32_t address; std::uint32_t size; };
struct MemoryBlockTable { std::map<std::int32_t, MemoryBlock> blocks; };
inline MemoryBlockTable g_memblk;

inline std::uint32_t user_mem_alloc(std::uint32_t size, bool from_top,
                                    std::uint32_t grain = 16u,
                                    std::uint32_t size_grain = 16u,
                                    bool above = false);

// What user_mem_alloc() does when the PSP's memory is full.
inline std::uint32_t user_mem_alloc_above(std::uint32_t size, bool from_top, std::uint32_t grain, std::uint32_t size_grain) {
    static bool told = false;
    const std::uint32_t addr = user_mem_alloc(size, from_top, grain, size_grain, true);
    if (addr != 0u && !std::exchange(told, true))
        log_line("[sysmem] the PSP's memory is full: " + hex32(size) + " bytes at " + hex32(addr) + ", above it, are the first");
    return addr;
}

inline std::uint32_t user_mem_alloc(std::uint32_t size, bool from_top, std::uint32_t grain, std::uint32_t size_grain,
                                    bool above) {
    if (size == 0u) return 0u;
    if (grain < 16u) grain = 16u;
    if (size_grain < 16u) size_grain = 16u;
    const std::uint32_t alloc_size = align_up_pow2(size, size_grain);
    if (from_top) {
        for (int i = static_cast<int>(g_user_free.size()) - 1; i >= 0; --i) {
            const std::uint32_t bstart = g_user_free[i].first;
            const std::uint32_t bend = g_user_free[i].second;
            if ((bstart >= g_user_mem_end) != above || bend < alloc_size || bend - bstart < alloc_size) continue;
            const std::uint32_t raw = bend - alloc_size;
            const std::uint32_t addr = align_down_pow2(raw, grain);
            if (addr < bstart) continue;
            g_user_free.erase(g_user_free.begin() + i);
            if (addr > bstart) user_mem_add_free(bstart, addr);
            if (addr + alloc_size < bend) user_mem_add_free(addr + alloc_size, bend);
            return addr;
        }
        return above ? 0u : user_mem_alloc_above(size, from_top, grain, size_grain);
    }
    for (std::size_t i = 0; i < g_user_free.size(); ++i) {
        const std::uint32_t bstart = g_user_free[i].first;
        const std::uint32_t bend = g_user_free[i].second;
        if ((bstart >= g_user_mem_end) != above || bend - bstart < alloc_size) continue;
        const std::uint32_t addr = align_up_pow2(bstart, grain);
        if (addr < bstart || addr + alloc_size > bend) continue;
        g_user_free.erase(g_user_free.begin() + static_cast<std::ptrdiff_t>(i));
        if (addr > bstart) user_mem_add_free(bstart, addr);
        if (addr + alloc_size < bend) user_mem_add_free(addr + alloc_size, bend);
        return addr;
    }
    return above ? 0u : user_mem_alloc_above(size, from_top, grain, size_grain);
}

// Every guest thread stack allocated so far, [bottom, top): the trace masks them in ram_hash_nostack,
// since the recompiled build keeps MIPS frames there and the native build keeps frames on host fibers.
inline std::vector<std::pair<std::uint32_t, std::uint32_t>> g_thread_stack_ranges;

inline bool allocate_thread_stack(std::uint32_t stack_size, std::uint32_t &bottom, std::uint32_t &top) {
    const std::uint32_t addr = user_mem_alloc(stack_size, true, 16u, 16u);
    if (addr == 0u) return false;
    bottom = addr;
    top = addr + align_up_pow2(stack_size, 16u);
    g_thread_stack_ranges.emplace_back(bottom, top);
    return true;
}

inline void allocate_thread_stack_at_top(std::uint32_t size, std::uint32_t &bottom, std::uint32_t &top) {
    bottom = user_mem_alloc(size, true, 16u, 16u);
    top = bottom + align_up_pow2(size, 16u);
    g_thread_stack_ranges.emplace_back(bottom, top);
}


// Code address the guest stored in a structure the HLE reads. The native x64 build stores native function
// addresses and sets the hook that turns them into guest ones.
inline std::uint32_t (*g_code_address_to_guest)(std::uint32_t) = nullptr;
inline std::uint32_t load_code_address(Runtime &rt, std::uint32_t at) {
    const std::uint32_t code = rt.memory().load32(at);
    return g_code_address_to_guest != nullptr ? g_code_address_to_guest(code) : code;
}

// ---------- semaphores / flags / callbacks ----------
struct SemWaiter { std::int32_t uid; AllegrexContext ctx; std::int32_t requested; };
struct Semaphore { std::string name; std::int32_t count; std::int32_t maximum; std::vector<SemWaiter> waiters; };
struct SemTable { std::int32_t next_uid{0x300}; std::unordered_map<std::int32_t, Semaphore> sems; };
inline SemTable g_sems;

struct LwMutexWaiter { std::int32_t uid; std::uint32_t lock_count; std::uint32_t timeout_ptr; AllegrexContext ctx; };
struct LwMutexState {
    std::uint32_t workarea{};
    std::int32_t lock_level{};
    std::int32_t lock_thread{};
    std::uint32_t attr{};
    std::int32_t uid{};
    std::vector<LwMutexWaiter> waiters;
};
struct LwMutexTable { std::int32_t next_uid{0x500}; std::unordered_map<std::uint32_t, LwMutexState> muxes; };
inline LwMutexTable g_lwmux;
struct PlainMutex { std::string name; std::uint32_t attr{}; std::int32_t count{}; std::int32_t owner{-1}; std::vector<LwMutexWaiter> waiters; };
struct PlainMutexTable { std::int32_t next_uid{0x200}; std::unordered_map<std::int32_t, PlainMutex> entries; };
inline PlainMutexTable g_mutexes;
inline void write_lw_workarea(Runtime &rt, const LwMutexState &m) {
    if (!rt.memory().contains(m.workarea, 40u)) return;
    rt.memory().store32(m.workarea + 0u, static_cast<std::uint32_t>(m.lock_level));
    rt.memory().store32(m.workarea + 4u, static_cast<std::uint32_t>(m.lock_thread));
    rt.memory().store32(m.workarea + 8u, m.attr);
    rt.memory().store32(m.workarea + 12u, static_cast<std::uint32_t>(m.waiters.size()));
    rt.memory().store32(m.workarea + 16u, static_cast<std::uint32_t>(m.uid));
}
inline bool lw_try_acquire(Runtime &rt, LwMutexState &m, std::uint32_t lock_count) {
    const std::int32_t cur = g_threads.current_uid;
    if (m.lock_level == 0) {
        m.lock_level += static_cast<std::int32_t>(lock_count);
        m.lock_thread = cur;
        write_lw_workarea(rt, m);
        return true;
    }
    if (m.lock_thread == cur && (m.attr & 0x200u) != 0u) {
        m.lock_level += static_cast<std::int32_t>(lock_count);
        write_lw_workarea(rt, m);
        return true;
    }
    return false;
}
inline void lw_wake_waiter(Runtime &rt, LwMutexState &m) {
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
struct FlagTable { std::int32_t next_uid{0x600}; std::unordered_map<std::int32_t, EventFlag> flags; };
inline FlagTable g_flags;

struct Callback { std::string name; std::uint32_t function; std::uint32_t arg; std::uint32_t notify_count; std::uint32_t notify_arg; std::int32_t owner{-1}; };
struct CallbackTable { std::int32_t next_uid{0x200}; std::unordered_map<std::int32_t, Callback> cbs; };
inline CallbackTable g_callbacks;
inline bool g_in_callback = false;

// Runs one guest function synchronously on the current thread's context (used
// by sceKernelCheckCallback). Imports leave the generated unit through their
// registered import wrappers and the loop re-enters at the return PC.
inline bool run_guest_call(Runtime &rt, AllegrexContext &cb, std::uint32_t entry,
                           std::uint32_t a0, std::uint32_t a1, std::uint32_t a2) {
    constexpr std::uint32_t kReturnTrap = 0x00000008u;
    cb.pc = entry;
    cb.set_gpr(4, a0);
    cb.set_gpr(5, a1);
    cb.set_gpr(6, a2);
    cb.set_gpr(31, kReturnTrap);
    cb.set_gpr(2, 0u);
    for (int guard = 0; guard < 1000000; ++guard) {
        if (cb.pc == kReturnTrap) return true;
        if (rt.stopped() || !rt.has_function(cb.pc)) return false;
        if (!rt.invoke_isolated_aot(cb.pc, cb)) return false;
    }
    return false;
}

// Run kernel alarm handlers due at the current virtual time on the idle0
// thread identity. Stack scratch is saved/restored so guest RAM state matches.
inline void fire_due_alarms(Runtime &rt) {
    if (g_alarms.empty()) return;
    std::vector<AlarmEntry> due;
    for (auto &[uid, alarm] : g_alarms) {
        if (alarm.next_ns <= g_virtual_time_ns) {
            due.push_back(alarm);
            do { alarm.next_ns += alarm.interval_ns; } while (alarm.next_ns <= g_virtual_time_ns);
        }
    }
    if (due.empty()) return;
    std::sort(due.begin(), due.end(), [](const AlarmEntry &a, const AlarmEntry &b) { return a.uid < b.uid; });
    constexpr std::uint32_t kScratch = 0x08010000u;
    constexpr std::size_t kScratchSize = 0x100u;
    std::vector<std::uint8_t> saved(kScratchSize);
    const bool has_scratch = rt.memory().contains(kScratch, kScratchSize);
    if (has_scratch) rt.memory().copy_out(kScratch, saved);
    for (const auto &alarm : due) {
        const std::int32_t prev_uid = g_threads.current_uid;
        const std::string prev_name = current_thread_name();
        g_threads.current_uid = static_cast<std::int32_t>(g_idle0_uid);
        psprecomp::set_runtime_thread_identity(static_cast<std::int32_t>(g_idle0_uid), "idle0");
        if (has_scratch) std::memset(rt.memory().raw_pointer(kScratch, kScratchSize), 0, kScratchSize);
        AllegrexContext cb{};
        cb.gpr[29] = kScratch + static_cast<std::uint32_t>(kScratchSize);
        (void)run_guest_call(rt, cb, alarm.handler, alarm.common, 0u, 0u);
        if (has_scratch) rt.memory().copy_in(kScratch, std::span<const std::uint8_t>(saved));
        g_threads.current_uid = prev_uid;
        psprecomp::set_runtime_thread_identity(prev_uid, prev_name);
    }
}

// ---------- interrupts ----------
struct SubIntr { std::uint32_t handler; std::uint32_t arg; bool enabled; };
inline std::map<std::uint32_t, SubIntr> g_subintrs; // key intno<<8 | subno

// GE callback records and pending callback queue (kind: 0 signal, 1 finish).
struct GeCallbackRecord {
    std::uint32_t signal_func = 0, signal_arg = 0;
    std::uint32_t finish_func = 0, finish_arg = 0;
};
inline std::map<int, GeCallbackRecord> g_ge_callbacks;
struct PendingGeCallback { int cbid; int kind; std::uint32_t arg; std::uint32_t end_addr; };
inline std::vector<PendingGeCallback> g_ge_pending_callbacks;

struct HleDeferredOp {
    std::uint32_t func = 0;
    std::uint32_t nargs = 0;
    std::uint32_t args[8]{};
    std::int32_t arg1_from = -1; // index of an earlier op whose result replaces args[1]
    std::uint32_t result = 0;
};
enum class AsyncKind { SubInterrupt, UserCallback, HleDelay };
struct AsyncFrame {
    AllegrexContext resume{};
    AsyncKind kind{AsyncKind::SubInterrupt};
    std::vector<std::uint32_t> handler_keys;
    std::size_t next_handler{};
    std::uint64_t delay_us{};
    bool vblank_wait{};
    std::vector<PendingGeCallback> pending_callbacks;
    std::vector<HleDeferredOp> hle_ops;
    std::size_t hle_next{};
    std::function<void(Runtime &, AllegrexContext &, std::vector<HleDeferredOp> &)> hle_finish;
};
inline std::unordered_map<std::int32_t, std::vector<AsyncFrame>> g_async_frames;
inline std::unordered_map<std::int32_t, std::uint32_t> g_callback_depth;
inline bool current_thread_in_callback() {
    auto it = g_async_frames.find(g_threads.current_uid);
    if (it != g_async_frames.end() && !it->second.empty()) return true;
    auto depth = g_callback_depth.find(g_threads.current_uid);
    return depth != g_callback_depth.end() && depth->second != 0u;
}
inline constexpr std::uint32_t kHleTrampolinePc = 0x0000000Cu;

// Runs queued guest callbacks for a deferred HLE syscall, lowering SP by the
// PPSSPP hleEnqueueCall scratch frame (16-byte marker + 16+4*nargs rounded).
// Returns true if a callback was started (ctx.pc replaced); false once the
// finish continuation has restored the caller context.
inline bool start_hle_deferred(Runtime &rt, AllegrexContext &ctx, AsyncFrame &frame) {
    const std::int32_t uid = g_threads.current_uid;
    if (frame.hle_next >= frame.hle_ops.size()) {
        AllegrexContext res = frame.resume;
        frame.hle_finish(rt, res, frame.hle_ops);
        auto it = g_async_frames.find(uid);
        if (it != g_async_frames.end() && !it->second.empty()) {
            it->second.pop_back();
            if (it->second.empty()) g_async_frames.erase(it);
        }
        ctx = res;
        g_in_callback = !g_async_frames.empty();
        flush_pending_trace_call(uid, res.gpr[2]);
        return false;
    }
    const HleDeferredOp &op = frame.hle_ops[frame.hle_next++];
    AllegrexContext call = frame.resume;
    const std::uint32_t scratch = 16u + ((16u + 4u * op.nargs + 15u) & ~15u);
    call.gpr[29] = frame.resume.gpr[29] - scratch;
    for (std::uint32_t i = 0; i < op.nargs && i < 8u; ++i) call.gpr[4u + i] = op.args[i];
    if (op.arg1_from >= 0) call.gpr[5] = frame.hle_ops[static_cast<std::size_t>(op.arg1_from)].result;
    call.gpr[31] = 0x00000004u;
    call.pc = op.func;
    ctx = call;
    g_in_callback = true;
    return true;
}

inline void gt_hle_deferred_trampoline(Runtime &rt, AllegrexContext &ctx) {
    const std::int32_t uid = g_threads.current_uid;
    auto it = g_async_frames.find(uid);
    if (it == g_async_frames.end() || it->second.empty() ||
        it->second.back().kind != AsyncKind::HleDelay) {
        rt.stop("HLE deferred trampoline without pending frame at " + hex32(ctx.pc));
        return;
    }
    (void)start_hle_deferred(rt, ctx, it->second.back());
}

inline void schedule_hle_deferred(
    Runtime &rt, AllegrexContext &ctx, std::uint64_t delay_ns, std::uint32_t retval,
    std::vector<HleDeferredOp> ops,
    std::function<void(Runtime &, AllegrexContext &, std::vector<HleDeferredOp> &)> finish) {
    const std::int32_t uid = g_threads.current_uid;
    AsyncFrame frame{};
    frame.resume = wait_context(ctx, retval);
    frame.kind = AsyncKind::HleDelay;
    frame.hle_ops = std::move(ops);
    frame.hle_finish = std::move(finish);
    g_async_frames[uid].push_back(std::move(frame));
    auto it = g_threads.threads.find(uid);
    if (it == g_threads.threads.end()) {
        ctx.set_gpr(2, 0x80020198u);
        return;
    }
    ThreadRecord &t = it->second;
    t.suspended = g_async_frames[uid].back().resume;
    t.suspended.pc = kHleTrampolinePc;
    delay_until(t, g_virtual_time_ns + delay_ns);
    (void)activate_next_thread(rt, ctx, "hle-deferred");
}

// Start the next queued GE callback in this user-callback frame from the saved
// caller state. Returns false when none remain.
inline bool start_next_ge_callback(Runtime &rt, AllegrexContext &ctx, AsyncFrame &frame) {
    (void)rt;
    while (!frame.pending_callbacks.empty()) {
        const PendingGeCallback p = frame.pending_callbacks.front();
        frame.pending_callbacks.erase(frame.pending_callbacks.begin());
        const auto it = g_ge_callbacks.find(p.cbid);
        if (it == g_ge_callbacks.end()) continue;
        const std::uint32_t fn = p.kind == 0 ? it->second.signal_func : it->second.finish_func;
        const std::uint32_t arg = p.kind == 0 ? it->second.signal_arg : it->second.finish_arg;
        if (fn == 0u) continue;
        ctx = frame.resume;
        ctx.pc = fn;
        ctx.set_gpr(4, p.arg & 0xFFFFu);
        ctx.set_gpr(5, arg);
        ctx.set_gpr(6, p.end_addr);
        ctx.set_gpr(31, 0x00000004u);
        g_in_callback = true;
        return true;
    }
    return false;
}

// Queue GE callbacks to run before the current HLE call returns to its caller.
inline void schedule_ge_callbacks(Runtime &rt, AllegrexContext &ctx) {
    if (g_ge_pending_callbacks.empty()) return;
    const std::int32_t uid = g_threads.current_uid;
    AsyncFrame frame{};
    frame.resume = ctx;
    frame.resume.pc = ctx.gpr[31];
    frame.kind = AsyncKind::UserCallback;
    frame.pending_callbacks = std::move(g_ge_pending_callbacks);
    g_ge_pending_callbacks.clear();
    g_async_frames[uid].push_back(std::move(frame));
    AsyncFrame &stored = g_async_frames[uid].back();
    if (start_next_ge_callback(rt, ctx, stored)) return;
    g_async_frames[uid].pop_back();
    if (g_async_frames[uid].empty()) g_async_frames.erase(uid);
}

inline bool in_vblank_interrupt() {
    const auto it = g_async_frames.find(g_threads.current_uid);
    return it != g_async_frames.end() && !it->second.empty() &&
           it->second.back().kind == AsyncKind::SubInterrupt;
}

inline void gt_callback_return(Runtime &rt, AllegrexContext &ctx) {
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
    if (frame.kind == AsyncKind::HleDelay) {
        frame.hle_ops[frame.hle_next - 1u].result = ctx.gpr[2];
        (void)start_hle_deferred(rt, ctx, frame);
        return;
    }
    // User callback frame: run any remaining queued callbacks, then restore the
    // suspended HLE caller context.
    if (start_next_ge_callback(rt, ctx, frame)) return;
    ctx = frame.resume;
    it->second.pop_back();
    if (it->second.empty()) g_async_frames.erase(it);
    g_in_callback = !g_async_frames.empty();
    if (auto cur = g_threads.threads.find(uid); cur != g_threads.threads.end()) cur->second.state = ThreadState::Running;
}

inline bool dispatch_vblank_interrupt(Runtime &rt, AllegrexContext &ctx, std::uint64_t delay_us) {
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
    current->second.suspended = handler;
    delay_until(current->second, g_virtual_time_ns + delay_us * 1000ull);
    if (!activate_next_thread(rt, ctx, "vblank-interrupt"))
        rt.stop("PSP scheduler deadlock while waiting for VBlank interrupt");
    return true;
}

// ---------- IO (gt::vfs::Vfs backed) ----------
inline gt::vfs::Vfs g_vfs;
inline bool g_vfs_ready = false;
inline std::uint32_t g_psp_language = 1u; // sceUtility system language: 1 English, 2 French, 3 Spanish
struct PspIoTable {
    std::int32_t next_fd = 3;
    std::int32_t next_dir_fd = 0x100;
    std::unordered_map<std::int32_t, int> fds;
    std::unordered_map<std::int32_t, int> dirs;
};
inline PspIoTable g_psp_io;
inline std::ofstream g_path_log;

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
inline gt::ge::GeEngine *g_ge_engine = nullptr;
inline int g_ge_next_callback_id = 0;
struct GeQueueOps {
    std::function<int(std::uint32_t, std::uint32_t, int, std::uint32_t, bool)> enqueue;
    std::function<int(int, int)> list_sync;
    std::function<int(int)> draw_sync;
    std::function<void()> run;
};
inline GeQueueOps g_ge_ops;
inline bool g_first_ge_seen = false;
inline bool g_vblank_interrupt_armed = false;
inline std::string g_ge_backend_name = "exact";

inline void process_vblank_boundary(Runtime &rt, AllegrexContext *ctx) {
    for (const auto &[key, sub] : g_subintrs) {
        if ((key >> 8u) != 30u || !sub.enabled || sub.handler == 0u) continue;
        AllegrexContext handler{};
        if (ctx != nullptr) handler = *ctx;
        handler.set_gpr(4, key & 0xFFu);
        handler.set_gpr(5, sub.arg);
        handler.set_gpr(31, 0u);
        // shortcut: synchronous isolated call handles pure register/memory
        // sub-handlers (GT's vblank handler); HLE-calling handlers need a
        // dispatcher async frame.
        (void)rt.invoke_isolated_aot(sub.handler, handler);
    }
}

inline bool flag_matches(const EventFlag &f, std::uint32_t bits, std::uint32_t mode) {
    const bool is_or = (mode & 1u) != 0u;
    if (is_or) return (f.pattern & bits) != 0u;
    return (f.pattern & bits) == bits;
}

inline void wake_flag_waiters(Runtime &rt, std::int32_t flag_uid) {
    auto it = g_flags.flags.find(flag_uid);
    if (it == g_flags.flags.end()) return;
    EventFlag &f = it->second;
    for (auto w = f.waiters.begin(); w != f.waiters.end();) {
        if (flag_matches(f, w->bits, w->mode)) {
            std::uint32_t result = f.pattern;
            const bool wait_clear = (w->mode & 0x20u) != 0u;
            if (wait_clear) f.pattern &= ~w->bits;
            if (w->out != 0u && rt.memory().contains(w->out, 4u))
                rt.memory().store32(w->out, result);
            w->ctx.set_gpr(2, 0u);
            enqueue_continuation(w->uid, w->ctx);
            w = f.waiters.erase(w);
            if (wait_clear) break;
        } else ++w;
    }
}


struct RecentHleCall {
    std::uint32_t t_us{};
    std::int32_t tid{};
    std::uint32_t nid{};
    std::uint32_t args[4]{};
    std::uint32_t ret{};
    std::uint32_t has_ret{};
    char name[32]{};
};
inline RecentHleCall g_recent_hle[2048];
inline std::uint64_t g_recent_hle_next = 0;
inline void record_recent_hle(const std::string &name, std::uint32_t nid, std::int32_t tid,
                              const std::uint32_t *args, std::optional<std::uint32_t> ret) {
    RecentHleCall &slot = g_recent_hle[g_recent_hle_next % 2048u];
    ++g_recent_hle_next;
    slot = RecentHleCall{};
    slot.t_us = static_cast<std::uint32_t>(virtual_time_us());
    slot.tid = tid;
    slot.nid = nid;
    for (int i = 0; i < 4; ++i) slot.args[i] = args[i];
    slot.ret = ret ? *ret : 0u;
    slot.has_ret = ret ? 1u : 0u;
    const std::size_t n = std::min<std::size_t>(name.size(), sizeof(slot.name) - 1u);
    std::memcpy(slot.name, name.data(), n);
    slot.name[n] = '\0';
}

inline void hle_register(Runtime &rt, std::string lib, std::uint32_t nid,
                         std::function<void(Runtime &, AllegrexContext &)> fn) {
    if (!g_trace) {
        if (std::getenv("GT_RECENT_HLE") == nullptr) {
            rt.register_hle(lib, nid, std::move(fn));
            return;
        }
        std::string name = import_display_name(lib, nid);
        rt.register_hle(lib, nid,
            [lib, nid, name, fn = std::move(fn)](Runtime &r, AllegrexContext &ctx) {
                const std::uint32_t a[4] = {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]};
                const std::int32_t tid = g_threads.current_uid;
                const auto token = psprecomp::capture_runtime_execution_context();
                fn(r, ctx);
                std::optional<std::uint32_t> ret;
                if (psprecomp::runtime_execution_context_matches(token)) ret = ctx.gpr[2];
                record_recent_hle(name, nid, tid, a, ret);
            });
        return;
    }
    std::string name = import_display_name(lib, nid);
    rt.register_hle(lib, nid,
        [lib, nid, name, fn = std::move(fn)](Runtime &r, AllegrexContext &ctx) {
            const std::uint32_t a[4] = {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]};
            const std::int32_t tid = g_threads.current_uid;
            static const bool g_ra_log = std::getenv("GT_RA_LOG") != nullptr;
            if (g_ra_log) {
                const std::string tname_now = current_thread_name();
                const char *ra_thread = std::getenv("GT_RA_LOG_THREAD");
                if (tname_now == "user_main" || tname_now == "PDI:00000009" ||
                    (ra_thread != nullptr && tname_now == ra_thread))
                    log_line("[hle-ra] us=" + std::to_string(virtual_time_us()) + " " + tname_now +
                             " " + name + " ra=" + hex32(ctx.gpr[31]) + " a0=" + hex32(a[0]) +
                             " a1=" + hex32(a[1]) + " prio=" + std::to_string(thread_priority(tid)));
            }
            static const bool g_sched_dbg = std::getenv("GT_SCHED_TRACE") != nullptr;
            if (g_sched_dbg) {
                const std::string tname_now = current_thread_name();
                const std::uint32_t ra = ctx.gpr[31];
                const bool interesting_suspend = name == "sceKernelCpuSuspendIntr" &&
                    (ra == 0x08b349f8u || ra == 0x08b34b4cu || ra == 0x08b34c3cu || ra == 0x08b2e6ecu);
                const bool interesting_other = name == "sceKernelSleepThread" || name == "sceKernelWakeupThread";
                if ((tname_now == "user_main" || tname_now == "PDI:00000009") &&
                    (interesting_suspend || interesting_other)) {
                    auto hexw = [](std::uint32_t v) {
                        std::ostringstream os; os << "0x" << std::hex << std::setw(8) << std::setfill('0') << v; return os.str();
                    };
                    std::ostringstream line;
                    line << "[schedtr] us=" << std::dec << virtual_time_us() << " " << tname_now
                         << " " << name << " ra=" << hexw(ra)
                         << " s0=" << hexw(ctx.gpr[16]) << " s1=" << hexw(ctx.gpr[17])
                         << " s2=" << hexw(ctx.gpr[18]) << " sp=" << hexw(ctx.gpr[29]);
                    std::uint32_t ra_off = 0xFFFFFFFFu;
                    if (ra == 0x08b349f8u) ra_off = 0x18u;
                    else if (ra == 0x08b34b4cu) ra_off = 0x28u;
                    else if (ra == 0x08b347a4u) ra_off = 0x3cu;
                    else if (ra == 0x08b34c3cu) ra_off = 0x08u;
                    if (r.memory().contains(static_cast<std::uint32_t>(ctx.gpr[16]) - 4u, 0xb0u)) {
                        const std::uint32_t base = ctx.gpr[16] - 4u;
                        line << " base=" << hexw(base)
                             << " vt=" << hexw(r.memory().load32(base))
                             << " f38=" << hexw(r.memory().load32(base + 0x38u))
                             << " a4=" << hexw(r.memory().load32(base + 0xa4u))
                             << " a8=" << hexw(r.memory().load32(base + 0xa8u));
                    }
                    if (ra_off != 0xFFFFFFFFu) {
                        const std::uint32_t sp = ctx.gpr[29];
                        if (r.memory().contains(sp + ra_off, 4u))
                            line << " caller=" << hexw(r.memory().load32(sp + ra_off));
                        if (r.memory().contains(sp, 0x40u)) {
                            line << " stk=[";
                            for (std::uint32_t off = 0; off < 0x40u; off += 4u)
                                line << hexw(r.memory().load32(sp + off)) << " ";
                            line << "]";
                        }
                    }
                    const std::uint32_t obj = ctx.gpr[16];
                    if (r.memory().contains(obj, 0x30u)) {
                        line << " obj:";
                        for (std::uint32_t off = 0; off < 0x30u; off += 4u)
                            line << " " << hexw(r.memory().load32(obj + off));
                        auto walk = [&](std::uint32_t head, const char *tag) {
                            line << " " << tag << "=[";
                            std::uint32_t cur = head;
                            int guard = 0;
                            while (cur != 0u && r.memory().contains(cur, 8u) && guard++ < 8) {
                                line << hexw(cur) << "(" << hexw(r.memory().load32(cur)) << ","
                                     << std::hex << r.memory().load32(cur + 4u) << std::dec << ") ";
                                cur = r.memory().load32(cur);
                            }
                            line << "]";
                        };
                        walk(r.memory().load32(obj + 0x00u), "l00");
                        walk(r.memory().load32(obj + 0x08u), "l08");
                        walk(r.memory().load32(obj + 0x10u), "l10");
                    }
                    log_line(line.str());
                }
            }
            const std::string tname = current_thread_name();
            std::size_t hle_frames_before = 0u;
            if (g_trace) {
                if (const auto it0 = g_async_frames.find(tid); it0 != g_async_frames.end())
                    for (const auto &f0 : it0->second)
                        if (f0.kind == AsyncKind::HleDelay) ++hle_frames_before;
            }
            const auto token = psprecomp::capture_runtime_execution_context();
            fn(r, ctx);
            std::optional<std::uint32_t> ret;
            if (psprecomp::runtime_execution_context_matches(token)) ret = ctx.gpr[2];
            if (std::getenv("GT_RECENT_HLE") != nullptr)
                record_recent_hle(name, nid, tid, a, ret);
            if (g_trace) {
                const bool switched = g_threads.current_uid != tid;
                const auto th = g_threads.threads.find(tid);
                const bool resumable = switched && th != g_threads.threads.end() &&
                                       th->second.state != ThreadState::Completed;
                // A deferred HLE callback frame runs guest callbacks before the
                // HLE call completes (PPSSPP logs the outer call after them); if
                // the same thread resumes at the trampoline, log on flush.
                const auto af = g_async_frames.find(tid);
                const bool deferred = ctx.pc == kHleTrampolinePc && af != g_async_frames.end() &&
                                      !af->second.empty() && af->second.back().kind == AsyncKind::HleDelay;
                if (resumable || deferred) {
                    std::size_t hle_frames_after = 0u;
                    if (const auto af2 = g_async_frames.find(tid); af2 != g_async_frames.end())
                        for (const auto &f2 : af2->second)
                            if (f2.kind == AsyncKind::HleDelay) ++hle_frames_after;
                    const bool deferred_call = hle_frames_after > hle_frames_before;
                    g_pending_trace_calls[tid].push_back(
                        PendingTraceCall{lib, nid, name, {a[0], a[1], a[2], a[3]}, deferred_call});
                } else {
                    g_trace->call(lib, nid, name, a, ret, tid, tname, virtual_time_us());
                    if (g_trace_stop_after_first_reads && name == "sceIoRead" && ret && *ret == 0x276u) {
                        r.stop("first GT.VOL read reached");
                    }
                    if (name == "sceGeListEnQueue" && !g_trace_first_ge) {
                        g_trace_first_ge = true;
                        g_trace->state("first_ge", r.cpu().pc, virtual_time_us(), tid, tname);
                    }
                    if (g_trace_max_calls != 0u && g_trace->calls() >= g_trace_max_calls)
                        r.stop("trace call limit reached");
                }
            }
        });
}
} // namespace

