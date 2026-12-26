// G3 Adhoc VM redirect dispatch table and per-run VM switch helpers.
//
// Modes:
//  - recompiled: untouched EBOOT VM oracle (valid only in gt_headless/gt_play).
//  - gtts:       dispatches the VM entry points to the Rust gtts-vm via GttsBridge.
//  - readable:   dispatches the same entry points to the readable C VM over the
//                guest arena (rewrite/adhoc) through gtts_redirect_readable.
//
// The dispatch core is free of psprecomp/game includes so gtts_redirect_tests can
// exercise it without the recompiled runtime. Runtime installation is header-inline
// and guarded by __has_include("psprecomp/runtime.hpp").
#ifndef GT_ADHOC_GTTS_REDIRECT_HPP
#define GT_ADHOC_GTTS_REDIRECT_HPP

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace gt::adhoc {

enum class AdhocVmMode {
    Recompiled = 0,
    Gtts = 1,
    Readable = 2,
};

constexpr std::uint32_t kPspUserLoadBase = 0x08804000u;

struct VmEntryPoint {
    const char* id;
    const char* description;
    std::uint32_t elf_address;
    std::uint32_t runtime_address() const { return kPspUserLoadBase + elf_address; }
};

// Entry-point table of the runtime redirection. Any additional indirect entry discovered while wiring G3 must be
// added here with EBOOT evidence before it can be redirected.
inline const std::vector<VmEntryPoint>& vm_entry_points() {
    static const std::vector<VmEntryPoint> table = {
        {"load_file", "file/string-stream module loader (load_file)", 0x002987b8u},
        {"load_string", "in-memory ADCH012 module loader", 0x00298998u},
        {"thread_ctor", "thread constructor", 0x0025e9fcu},
        {"thread_new", "thread factory", 0x0025eab8u},
        {"group_runner", "thread group runner", 0x0025d018u},
        {"thread_run", "thread run / VM step loop", 0x0025ff1cu},
        {"vm_step", "VM step", 0x0025fc5cu},
        {"call_code", "frame call helper", 0x0025edc8u},
        {"error_notify", "VM error notification", 0x0025e908u},
    };
    return table;
}

inline std::optional<AdhocVmMode> parse_adhoc_vm_mode(std::string_view text) {
    if (text == "recompiled") return AdhocVmMode::Recompiled;
    if (text == "gtts") return AdhocVmMode::Gtts;
    if (text == "readable") return AdhocVmMode::Readable;
    return std::nullopt;
}
inline const char* adhoc_vm_mode_name(AdhocVmMode mode) {
    switch (mode) {
        case AdhocVmMode::Gtts: return "gtts";
        case AdhocVmMode::Readable: return "readable";
        case AdhocVmMode::Recompiled: return "recompiled";
    }
    return "unknown";
}

// Standalone gt_adhoc_run offers only gtts|readable; recompiled is the in-game oracle.
inline bool mode_allowed_in_runtime(AdhocVmMode) { return true; }
inline bool mode_allowed_standalone(AdhocVmMode mode) { return mode != AdhocVmMode::Recompiled; }
// Returns an empty string when allowed, otherwise a stable diagnostic.
inline std::string mode_rejection_reason(AdhocVmMode mode, bool standalone) {
    if (standalone && mode == AdhocVmMode::Recompiled) {
        return "gt_adhoc_run does not offer --vm recompiled: the recompiled VM oracle is available only in gt_headless/gt_play --adhoc-vm recompiled";
    }
    return {};
}

inline const VmEntryPoint* find_entry_point(std::string_view id) {
    for (const auto& entry : vm_entry_points()) if (id == entry.id) return &entry;
    return nullptr;
}
inline const VmEntryPoint* find_entry_by_elf_address(std::uint32_t elf_address) {
    for (const auto& entry : vm_entry_points()) if (entry.elf_address == elf_address) return &entry;
    return nullptr;
}
inline const VmEntryPoint* find_entry_by_runtime_address(std::uint32_t runtime_address) {
    for (const auto& entry : vm_entry_points()) if (entry.runtime_address() == runtime_address) return &entry;
    return nullptr;
}

// A redirect target receives one installation callback per redirected entry point.
// The real runtime target registers a wrapper function; tests use a recording target.
class RedirectTarget {
public:
    virtual ~RedirectTarget() = default;
    // mode is never Recompiled (the oracle installs no wrappers).
    virtual bool install(const VmEntryPoint& entry, AdhocVmMode mode, const std::string& wrapper_name) = 0;
    // Called when an indirect VM helper call is encountered that is not in the table.
    virtual void report_unsupported_indirect(std::uint32_t runtime_address, const std::string& diagnostic) = 0;
};

struct RedirectInstallResult {
    AdhocVmMode mode = AdhocVmMode::Recompiled;
    int installed = 0;
    int failed = 0;
    std::vector<std::string> diagnostics;
    bool ok() const { return failed == 0; }
};

// Installs wrappers for gtts/readable. Recompiled installs nothing (oracle untouched).
RedirectInstallResult install_redirect_table(RedirectTarget& target, AdhocVmMode mode);

// Classifies an arbitrary runtime address reached by an indirect VM helper call.
// Returns empty diagnostics when the address is a redirected entry point (or not a VM
// helper); otherwise returns a diagnostic naming the unknown address (no silent
// fallback to the recompiled VM inside a gtts/readable run).
struct IndirectCallResult {
    bool handled = false;
    std::string diagnostic;
};
IndirectCallResult diagnose_indirect_vm_call(AdhocVmMode mode, std::uint32_t runtime_address);

// Readable VM adapter entry point implemented in gtts_redirect_readable.cpp.
// Returns 0 on success; fills out_json with a runner result object (see gt_adhoc_run)
// or a diagnostic error. Declared here so both the standalone runner and the runtime
// dispatch share one adapter.
struct ReadableRunRequest {
    std::string module_path;
    std::string entry;        // empty = module root
    int argc = 0;
    const void* argv_values = nullptr; // HValue-compatible array (see gtts_bridge.hpp)
    bool trace = false;
};
struct ReadableRunResult {
    bool ok = false;
    std::string json;          // runner-compatible JSON result when ok/diagnostic
    std::string error_code;
    std::string error_message;
    bool has_error_position = false;
    int error_pc = -1;
    int error_line = -1;
    std::string error_frame;
};
ReadableRunResult run_readable_module(const ReadableRunRequest& request);

}  // namespace gt::adhoc

// ---------------------------------------------------------------------------
// Header-inline psprecomp runtime integration.
// In apps built with lcs-recomp (gt_headless/gt_play) this installs dispatch
// wrappers when the backend hooks are linked; otherwise the selected gtts/readable
// mode stops with an explicit diagnostic instead of silently running the oracle.
// ---------------------------------------------------------------------------
#if defined(__has_include)
#if __has_include("psprecomp/runtime.hpp") && __has_include("psprecomp/allegrex_context.hpp")
#define GT_ADHOC_HAVE_PSPRECOMP_RUNTIME 1
#include "psprecomp/runtime.hpp"
#include "psprecomp/allegrex_context.hpp"

extern "C" {
// Weak backend hooks supplied by the linked gtts/readable runtime bridge.
// Return 1 if the hook handled the VM entry, 0 if this build has no backend,
// negative for a diagnostic error (ctx.pc/runtime stop).
int gt_adhoc_runtime_dispatch(const char* entry_id, psprecomp::Runtime* rt,
                              psprecomp::AllegrexContext* ctx) __attribute__((weak));
// Raw prologue hook: generated units execute same-unit calls with a direct
// goto, bypassing the runtime's per-address function table.  The generated
// function entry always calls raw_hook_prologue; returning true unwinds the
// unit so the wrapper/dispatch can handle the entry instead.
int gt_adhoc_runtime_prologue(psprecomp::Runtime* rt, psprecomp::AllegrexContext* ctx,
                              std::uint32_t pc) __attribute__((weak));
}

namespace gt::adhoc {

namespace detail {
inline psprecomp::Runtime* g_redirect_runtime = nullptr;
inline std::string g_redirect_mode = "recompiled";
inline psprecomp::Runtime::RawHookPrologueFn g_installed_prologue = nullptr;

inline void redirect_wrapper_load_file(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    if (gt_adhoc_runtime_dispatch != nullptr &&
        gt_adhoc_runtime_dispatch("load_file", &rt, &ctx) != 0) {
        return;
    }
    rt.stop("adhoc_vm redirect backend not linked: load_file");
}
inline void redirect_wrapper_load_string(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    if (gt_adhoc_runtime_dispatch != nullptr &&
        gt_adhoc_runtime_dispatch("load_string", &rt, &ctx) != 0) {
        return;
    }
    rt.stop("adhoc_vm redirect backend not linked: load_string");
}
inline void redirect_wrapper_thread_ctor(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    if (gt_adhoc_runtime_dispatch != nullptr &&
        gt_adhoc_runtime_dispatch("thread_ctor", &rt, &ctx) != 0) {
        return;
    }
    rt.stop("adhoc_vm redirect backend not linked: thread_ctor");
}
inline void redirect_wrapper_thread_new(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    if (gt_adhoc_runtime_dispatch != nullptr &&
        gt_adhoc_runtime_dispatch("thread_new", &rt, &ctx) != 0) {
        return;
    }
    rt.stop("adhoc_vm redirect backend not linked: thread_new");
}
inline void redirect_wrapper_group_runner(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    if (gt_adhoc_runtime_dispatch != nullptr &&
        gt_adhoc_runtime_dispatch("group_runner", &rt, &ctx) != 0) {
        return;
    }
    rt.stop("adhoc_vm redirect backend not linked: group_runner");
}
inline void redirect_wrapper_thread_run(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    if (gt_adhoc_runtime_dispatch != nullptr &&
        gt_adhoc_runtime_dispatch("thread_run", &rt, &ctx) != 0) {
        return;
    }
    rt.stop("adhoc_vm redirect backend not linked: thread_run");
}
inline void redirect_wrapper_vm_step(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    if (gt_adhoc_runtime_dispatch != nullptr &&
        gt_adhoc_runtime_dispatch("vm_step", &rt, &ctx) != 0) {
        return;
    }
    rt.stop("adhoc_vm redirect backend not linked: vm_step");
}
inline void redirect_wrapper_call_code(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    if (gt_adhoc_runtime_dispatch != nullptr &&
        gt_adhoc_runtime_dispatch("call_code", &rt, &ctx) != 0) {
        return;
    }
    rt.stop("adhoc_vm redirect backend not linked: call_code");
}
inline void redirect_wrapper_error_notify(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    if (gt_adhoc_runtime_dispatch != nullptr &&
        gt_adhoc_runtime_dispatch("error_notify", &rt, &ctx) != 0) {
        return;
    }
    rt.stop("adhoc_vm redirect backend not linked: error_notify");
}

inline bool raw_hook_prologue(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx,
                             std::uint32_t pc) {
    return gt_adhoc_runtime_prologue != nullptr &&
           gt_adhoc_runtime_prologue(&rt, &ctx, pc) != 0;
}

inline psprecomp::Runtime::RecompiledFunction wrapper_for(std::string_view id) {
    if (id == "load_file") return &redirect_wrapper_load_file;
    if (id == "load_string") return &redirect_wrapper_load_string;
    if (id == "thread_ctor") return &redirect_wrapper_thread_ctor;
    if (id == "thread_new") return &redirect_wrapper_thread_new;
    if (id == "group_runner") return &redirect_wrapper_group_runner;
    if (id == "thread_run") return &redirect_wrapper_thread_run;
    if (id == "vm_step") return &redirect_wrapper_vm_step;
    if (id == "call_code") return &redirect_wrapper_call_code;
    if (id == "error_notify") return &redirect_wrapper_error_notify;
    return nullptr;
}
}  // namespace detail

struct RuntimeRedirectTarget final : RedirectTarget {
    explicit RuntimeRedirectTarget(psprecomp::Runtime& runtime) : rt(runtime) {}
    bool install(const VmEntryPoint& entry, AdhocVmMode mode, const std::string& wrapper_name) override {
        auto fn = detail::wrapper_for(entry.id);
        if (fn == nullptr) return false;
        std::string name = wrapper_name + "_" + adhoc_vm_mode_name(mode);
        rt.register_function(entry.runtime_address(), fn, std::move(name));
        return true;
    }
    void report_unsupported_indirect(std::uint32_t runtime_address,
                                     const std::string& diagnostic) override {
        rt.stop("adhoc_vm unsupported indirect VM entry " + diagnostic + " at 0x" +
                [&]() {
                    static const char* hex = "0123456789abcdef";
                    std::string out(8, '0');
                    for (int i = 0; i < 8; ++i) out[7 - i] = hex[(runtime_address >> (4 * i)) & 0xf];
                    return out;
                }());
    }
    psprecomp::Runtime& rt;
};

// Inline runtime install: uses only header code so apps without the runtime library
// still parse --adhoc-vm and fail explicitly for gtts/readable until hooks are linked.
inline bool install_runtime_redirects(psprecomp::Runtime& rt, AdhocVmMode mode,
                                      std::string* error = nullptr) {
    detail::g_redirect_runtime = &rt;
    detail::g_redirect_mode = adhoc_vm_mode_name(mode);
    if (mode == AdhocVmMode::Recompiled) {
        return true; // untouched oracle
    }
    RuntimeRedirectTarget target(rt);
    for (const auto& entry : vm_entry_points()) {
        std::string wrapper_name = std::string("gtts_redirect_") + entry.id;
        if (!target.install(entry, mode, wrapper_name)) {
            if (error != nullptr) *error = std::string("failed to install redirect for ") + entry.id;
            return false;
        }
    }
    if (gt_adhoc_runtime_dispatch == nullptr) {
        // Still install the wrappers: the first VM entry will stop the runtime with an
        // explicit "backend not linked" diagnostic instead of silently using the oracle.
        if (error != nullptr)
            *error = std::string("adhoc_vm ") + adhoc_vm_mode_name(mode) +
                     " backend hooks not linked in this app build";
        return true;
    }
    if (mode == AdhocVmMode::Gtts) {
        if (gt_adhoc_runtime_prologue == nullptr) {
            if (error != nullptr)
                *error = "adhoc_vm gtts raw prologue hook not linked in this app build";
            return true;
        }
        // Generated units dispatch intra-unit calls directly.  The raw prologue lets
        // the backend intercept those calls at the redirected entry addresses.
        rt.set_raw_hook_prologue(&detail::raw_hook_prologue);
        detail::g_installed_prologue = &detail::raw_hook_prologue;
    }
    return true;
}

// The raw prologue install_runtime_redirects set (nullptr if none), for a later
// hook that must chain to it (the runtime has a single prologue slot).
inline psprecomp::Runtime::RawHookPrologueFn installed_raw_prologue() {
    return detail::g_installed_prologue;
}

}  // namespace gt::adhoc
#endif
#endif

#endif  // GT_ADHOC_GTTS_REDIRECT_HPP
