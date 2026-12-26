// G3 runtime dispatch backend for --adhoc-vm gtts (and readable later).
//
// The recompiled runtime installs wrappers from runtime/adhoc/gtts_redirect.hpp at
// the nine EBOOT Adhoc VM entry points; those wrappers call
// gt_adhoc_runtime_dispatch() below.  This file owns the guest-runtime bridge:
// guest-arena allocation/helpers (HCode loaders, thread objects, object-model
// helpers) and the dispatch into the Rust gtts-vm through GttsBridge.
#include "adhoc/gtts_redirect.hpp"
#include "adhoc/gtts_bridge.hpp"
#include "adhoc/route_trace.hpp"
#include "core/core.hpp"

#include <psprecomp/allegrex_context.hpp>
#include <psprecomp/runtime.hpp>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

void debug_native_probe(psprecomp::Runtime& rt);
void debug_module_define_test(psprecomp::Runtime& rt, std::uint32_t scope);
void log_guest_native_probe(psprecomp::Runtime& rt, std::uint32_t scope, const char* name);
std::string debug_object_string(psprecomp::Runtime& rt, std::uint32_t obj);

namespace {

constexpr std::uint32_t kGuestBase = 0x08804000u;
constexpr std::uint32_t kReturnTrap = 0x00000008u;

constexpr std::uint32_t G(std::uint32_t elf) { return kGuestBase + elf; }

// Guest helper functions (non-VM-entry EBOOT helpers, see rewrite/adhoc/adhoc.h).
constexpr std::uint32_t kGtAlloc = G(0x00257c20u);
constexpr std::uint32_t kGtFree = G(0x00257c54u);
constexpr std::uint32_t kGtHolderRelease = G(0x002579ecu);
constexpr std::uint32_t kGtHolderAssign = G(0x00257ad8u);
constexpr std::uint32_t kGtHolderCopy257ab8 = G(0x00257ab8u);
constexpr std::uint32_t kGtHolderCopyThunk2 = G(0x00272ab4u);
constexpr std::uint32_t kGtHolderCopy28c470 = G(0x0028c470u);
constexpr std::uint32_t kGtHolderInitEmpty = G(0x00272aa0u);
constexpr std::uint32_t kGtHvalueBaseCtor = G(0x00272accu);
constexpr std::uint32_t kGtObjRetain = G(0x00257a28u);
constexpr std::uint32_t kGtObjRelease = G(0x00257970u);
constexpr std::uint32_t kGtThreadShared = G(0x00258b28u);
constexpr std::uint32_t kGtVstackNew = G(0x0026e818u);
constexpr std::uint32_t kGtVectorReserveCtrl = G(0x0041eddcu);
constexpr std::uint32_t kGtFileStreamNew = G(0x002854c8u);
constexpr std::uint32_t kGtFileStreamOpen = G(0x0028517cu);
constexpr std::uint32_t kGtStringStreamNew = G(0x002675e0u);
constexpr std::uint32_t kAdhocReaderCtor = G(0x002a2740u);
constexpr std::uint32_t kAdhocStreamRead = G(0x002a21d8u);
constexpr std::uint32_t kAdhocReadSymbolTable = G(0x002a2b80u);
constexpr std::uint32_t kAdhocHcodeCtor = G(0x0028cfe4u);
constexpr std::uint32_t kAdhocCodeframeParse = G(0x0028d09cu);
constexpr std::uint32_t kGtVectorDestroyStr = G(0x0042bbf8u);
constexpr std::uint32_t kGtTreeFini = G(0x00409d50u);
constexpr std::uint32_t kGtHolderNullSlot = G(0x004f2ed8u);
constexpr std::uint32_t kGtThreadVtable = G(0x004c7980u);
constexpr std::uint32_t kGtDebugFlag = G(0x004fb20cu);

std::string hex32(std::uint32_t value) {
    char b[16];
    std::snprintf(b, sizeof(b), "0x%08x", value);
    return b;
}

int redirect_log_enabled() {
    static const int enabled = std::getenv("GT_GTSS_DISPATCH_DEBUG") != nullptr ? 1 : 0;
    return enabled;
}

void debug_log(const std::string& text) {
    if (redirect_log_enabled()) std::fprintf(stderr, "[gtts-dispatch] %s\n", text.c_str());
}

// ---------------------------------------------------------------------------
// Guest execution helper: call a recompiled EBOOT helper in an isolated guest
// context with its own stack, matching the oracle's call convention.
// ---------------------------------------------------------------------------
struct GuestState {
    psprecomp::Runtime* rt = nullptr;
    std::uint32_t gp = 0;
    std::uint32_t call_stack_base = 0;
    std::uint32_t call_stack_size = 0;
    std::uint32_t call_stack_cursor = 0;
    std::uint32_t scratch_base = 0;
    std::uint32_t scratch_size = 0;
    std::uint32_t scratch_cursor = 0;
};

GuestState& guest_state() {
    static GuestState state;
    return state;
}

struct LoadedModuleInfo {
    GttsModuleId rust_module = -1;
    std::uint32_t route_module = 0xffffffffu;
    std::uint32_t route_frame = 0xffffffffu;
    std::uint32_t nins = 0;
    std::string path;
};

struct GuestThreadInfo {
    std::uint32_t guest_thread = 0;
    std::uint32_t rust_thread = 0;
    std::uint32_t result_slot = 0;
    std::uint32_t code = 0;
    std::uint32_t route_frame = 0xffffffffu;
    std::uint32_t route_thread_id = 0;
    bool alive = true;
};

enum class GuestNativeKind {
    Module,
    Static,
    Method,
    ClassConstructor,
};

struct GuestNativeTarget {
    GuestNativeKind kind = GuestNativeKind::Module;
    std::uint32_t guest_obj = 0;
    std::uint32_t fn = 0;
    std::string name;
};

struct RuntimeDispatchState {
    psprecomp::Runtime* rt = nullptr;
    std::unique_ptr<gtts_adhoc::GttsBridge> bridge;
    std::unordered_map<std::uint32_t, LoadedModuleInfo> modules;
    std::unordered_map<std::uint32_t, GuestThreadInfo> threads;
    std::uint32_t next_route_thread_id = 1;
    std::unordered_map<std::string, std::uint32_t> guest_native_modules;
    std::unordered_map<std::string, GttsNativeId> guest_native_names;
    std::unordered_map<GttsNativeId, GuestNativeTarget> guest_native_targets;
    std::unordered_map<std::uint64_t, std::uint32_t> rust_to_guest_objects;
    GttsNativeId next_guest_native_id = 1000;
    // Route-trace nested module/frame registration:
    // rust module id -> first route frame id (root frame; nested frames contiguous).
    std::unordered_map<GttsModuleId, std::uint32_t> route_module_frames;
    std::uint32_t next_rust_module_id = 1;
    std::vector<std::uint32_t> guest_route_codes;
};

RuntimeDispatchState& runtime_state() {
    static RuntimeDispatchState state;
    return state;
}

bool resolve_runtime_native(RuntimeDispatchState& rs, const std::string& name, GttsNativeId* out_id);
void observe_loaded_module(RuntimeDispatchState& rs, const std::string& path,
                           const std::uint8_t* bytes, std::uint32_t len);
void guest_native_entry(gtts_adhoc::HValue* out, gtts_adhoc::NativeContext* ctx,
                        int argc, gtts_adhoc::HObject** argv);

bool ensure_bridge(psprecomp::Runtime& rt) {
    RuntimeDispatchState& rs = runtime_state();
    if (rs.rt != &rt || !rs.bridge) {
        rs = RuntimeDispatchState{};
        rs.rt = &rt;
        rs.next_rust_module_id = 1;
        gtts_adhoc::BridgeConfig cfg{};
        cfg.backend = gtts_adhoc::GttsObjectBackend::RecompiledGuest32;
        cfg.trace_enabled = true;
        cfg.trace_objects = false;
        cfg.allow_absolute_module_paths = true;
        std::error_code ec;
        const auto root = std::filesystem::absolute(std::filesystem::path("extracted/vol"), ec);
        if (!ec) cfg.module_root = root.lexically_normal().string();
        rs.bridge = std::make_unique<gtts_adhoc::GttsBridge>(cfg);
        if (!rs.bridge->valid()) {
            debug_log("failed to create GttsBridge for runtime dispatch");
            return false;
        }
        gtts_adhoc::GttsBridge* bridge_ptr = rs.bridge.get();
        RuntimeDispatchState* state_ptr = &rs;
        rs.bridge->set_native_resolver([state_ptr](const std::string& name, GttsNativeId* out) {
            return resolve_runtime_native(*state_ptr, name, out);
        });
        bridge_ptr->set_module_load_observer(
            [state_ptr](const std::string& path, const std::uint8_t* bytes, std::uint32_t len) {
                observe_loaded_module(*state_ptr, path, bytes, len);
            });
    }
    return true;
}

bool ensure_guest_arenas(psprecomp::Runtime& rt, std::uint32_t base_gp) {
    GuestState& gs = guest_state();
    if (gs.rt != &rt) {
        gs = GuestState{};
        gs.rt = &rt;
    }
    if (base_gp != 0) gs.gp = base_gp;
    if (gs.gp == 0) gs.gp = kGuestBase + 0x004e5390u;
    if (gs.call_stack_base == 0) {
        // Keep guest stacks stable for the runtime lifetime; user memory is plentiful.
        gs.call_stack_size = 0x80000u;
        gs.call_stack_base = gt::core::user_mem_alloc(gs.call_stack_size, true, 16u, 16u);
        if (gs.call_stack_base == 0) gs.call_stack_size = 0;
        gs.call_stack_cursor = gs.call_stack_base + gs.call_stack_size;
    }
    if (gs.scratch_base == 0) {
        gs.scratch_size = 0x40000u;
        gs.scratch_base = gt::core::user_mem_alloc(gs.scratch_size, true, 16u, 16u);
        if (gs.scratch_base == 0) gs.scratch_size = 0;
        gs.scratch_cursor = gs.scratch_base;
        if (gs.scratch_base != 0) rt.memory().zero(gs.scratch_base, gs.scratch_size);
    }
    return gs.call_stack_base != 0 && gs.scratch_base != 0;
}

struct ScratchMark {
    std::uint32_t saved_cursor = 0;
};

class GuestScratch {
public:
    explicit GuestScratch(psprecomp::Runtime& rt) : rt_(rt) {
        GuestState& gs = guest_state();
        saved_ = gs.scratch_cursor;
    }
    ~GuestScratch() {
        GuestState& gs = guest_state();
        gs.scratch_cursor = saved_;
    }
    std::uint32_t alloc(std::uint32_t bytes, std::uint32_t align = 4u) {
        GuestState& gs = guest_state();
        if (align < 4u) align = 4u;
        std::uint32_t cursor = (gs.scratch_cursor + align - 1u) & ~(align - 1u);
        if (cursor < gs.scratch_base || cursor - gs.scratch_base + bytes > gs.scratch_size) return 0;
        gs.scratch_cursor = cursor + bytes;
        rt_.memory().zero(cursor, bytes);
        return cursor;
    }
private:
    psprecomp::Runtime& rt_;
    std::uint32_t saved_ = 0;
};

std::uint32_t mem_u32(psprecomp::Runtime& rt, std::uint32_t address) {
    return rt.memory().contains(address, 4u) ? rt.memory().load32(address) : 0u;
}
void mem_set32(psprecomp::Runtime& rt, std::uint32_t address, std::uint32_t value) {
    if (rt.memory().contains(address, 4u)) rt.memory().store32(address, value);
}

bool guest_call_raw(psprecomp::Runtime& rt, std::uint32_t fn, const std::uint32_t* args,
                    std::size_t argc, std::uint32_t* out_v0, const char* what = nullptr) {
    if (fn == 0) return false;
    GuestState& gs = guest_state();
    if (gs.call_stack_base == 0 || gs.call_stack_cursor < gs.call_stack_base + 0x2000u) {
        debug_log(std::string("guest_call stack exhausted for ") + (what ? what : "?"));
        return false;
    }
    gs.call_stack_cursor -= 0x2000u;
    const std::uint32_t sp_top = (gs.call_stack_cursor + 0x2000u - 0x100u) & ~0xfu;
    struct StackPop {
        std::uint32_t* cursor;
        StackPop(std::uint32_t* c) : cursor(c) {}
        ~StackPop() { *cursor += 0x2000u; }
    } pop(&gs.call_stack_cursor);

    psprecomp::AllegrexContext c{};
    c.gpr.fill(0);
    c.gpr[28] = gs.gp;
    c.gpr[29] = sp_top;
    c.gpr[30] = sp_top;
    c.gpr[31] = kReturnTrap;
    for (std::size_t i = 0; i < argc && i < 4; ++i) c.gpr[4 + i] = args[i];
    // MIPS o32: arguments beyond the first four are passed on the stack
    // at sp+16 (the caller's argument area).
    for (std::size_t i = 4; i < argc && i < 8; ++i) {
        const std::uint32_t slot = sp_top + 16u + static_cast<std::uint32_t>((i - 4) * 4u);
        if (!rt.memory().contains(slot, 4u)) return false;
        rt.memory().store32(slot, args[i]);
    }
    c.pc = fn;
    std::uint32_t steps = 0;
    try {
        while (c.pc != kReturnTrap && c.pc != 0u) {
            if (++steps > 4'000'000u) {
                debug_log(std::string("guest_call step limit for ") + (what ? what : "?"));
                return false;
            }
            if (rt.stopped()) {
                debug_log(std::string("runtime stopped during ") + (what ? what : "?") + ": " + rt.stop_reason());
                return false;
            }
            if (!rt.has_function(c.pc)) {
                debug_log(std::string("guest_call missing function ") + hex32(c.pc) + " in " +
                           (what ? what : "?"));
                return false;
            }
            if (!rt.invoke_isolated_aot(c.pc, c)) {
                debug_log(std::string("guest_call invoke failed ") + hex32(c.pc) + " in " +
                           (what ? what : "?"));
                return false;
            }
        }
    } catch (const std::exception& ex) {
        debug_log(std::string("guest_call exception in ") + (what ? what : "?") + ": " + ex.what() +
                  " pc=" + hex32(c.pc) + " a0=" + hex32(c.gpr[4]) + " a1=" + hex32(c.gpr[5]) +
                  " a2=" + hex32(c.gpr[6]) + " a3=" + hex32(c.gpr[7]) +
                  " sp=" + hex32(c.gpr[29]) + " ra=" + hex32(c.gpr[31]) +
                  " v0=" + hex32(c.gpr[2]));
        if (c.gpr[29] != 0) {
            std::string stk;
            for (int i = 4; i < 16; ++i) {
                if (rt.memory().contains(c.gpr[29] + static_cast<std::uint32_t>(i * 4), 4u)) {
                    stk += " +" + std::to_string(i * 4) + "=" +
                           hex32(rt.memory().load32(c.gpr[29] + static_cast<std::uint32_t>(i * 4)));
                }
            }
            debug_log("guest stack:" + stk);
        }
        const std::uint32_t mgr = mem_u32(rt, G(0x00572da4u));
        if (mgr) {
            debug_log("mgr=" + hex32(mgr) + " +3c=" + hex32(mem_u32(rt, mgr + 0x3cu)) +
                      " +38=" + hex32(mem_u32(rt, mgr + 0x38u)) +
                      " +60=" + hex32(mem_u32(rt, mgr + 0x60u)));
        } else {
            debug_log("mgr=0");
        }
        return false;
    }
    if (out_v0) *out_v0 = c.gpr[2];
    return c.pc == kReturnTrap;
}

bool guest_call(psprecomp::Runtime& rt, std::uint32_t fn,
                std::initializer_list<std::uint32_t> args, std::uint32_t* out_v0 = nullptr,
                const char* what = nullptr) {
    std::vector<std::uint32_t> av(args);
    return guest_call_raw(rt, fn, av.data(), av.size(), out_v0, what);
}

std::uint32_t guest_call_u32(psprecomp::Runtime& rt, std::uint32_t fn,
                             std::initializer_list<std::uint32_t> args, const char* what = nullptr) {
    std::uint32_t v = 0;
    if (!guest_call(rt, fn, args, &v, what)) return 0;
    return v;
}

std::string guest_cow_string(psprecomp::Runtime& rt, std::uint32_t text, std::size_t max_len = 4096) {
    if (!text || !rt.memory().contains(text, 1u)) return {};
    std::size_t len = 0;
    if (rt.memory().contains(text - 12u, 4u)) len = rt.memory().load32(text - 12u);
    if (len == 0 || len > max_len || !rt.memory().contains(text, len)) {
        return rt.memory().read_c_string(text, max_len);
    }
    std::string out;
    out.resize(len);
    for (std::size_t i = 0; i < len; ++i) out[i] = static_cast<char>(rt.memory().load8(text + static_cast<std::uint32_t>(i)));
    return out;
}

std::string guest_string_slot(psprecomp::Runtime& rt, std::uint32_t slot) {
    if (!slot || !rt.memory().contains(slot, 4u)) return {};
    const std::uint32_t text = rt.memory().load32(slot);
    return guest_cow_string(rt, text);
}

bool read_file_bytes(const std::string& path, std::vector<std::uint8_t>& out) {
    if (!gt::core::g_vfs_ready) return false;
    std::vector<std::string> candidates;
    candidates.push_back(path);
    if (path.find(':') == std::string::npos) {
        candidates.push_back("disc0:" + (path.empty() || path[0] == '/' ? path : "/" + path));
        candidates.push_back("umd0:" + (path.empty() || path[0] == '/' ? path : "/" + path));
    }
    int fd = -1;
    for (const auto& c : candidates) {
        fd = gt::core::g_vfs.open(c, gt::vfs::PSP_O_RDONLY, 0);
        if (fd >= 0) break;
    }
    if (fd < 0) {
        // Script files are read by the game out of GT.VOL, not as loose ISO
        // files; use the extracted volume mirror when present.
        std::string rel = path;
        while (!rel.empty() && rel.front() == '/') rel.erase(rel.begin());
        const std::string host = "extracted/vol/" + rel;
        std::FILE* f = std::fopen(host.c_str(), "rb");
        if (!f) return false;
        out.clear();
        std::uint8_t buf[4096];
        for (;;) {
            const std::size_t got = std::fread(buf, 1, sizeof(buf), f);
            if (got == 0) break;
            out.insert(out.end(), buf, buf + got);
        }
        std::fclose(f);
        return !out.empty();
    }
    out.clear();
    std::uint8_t buf[4096];
    for (;;) {
        const std::int64_t got = gt::core::g_vfs.read(fd, buf, sizeof(buf));
        if (got <= 0) break;
        out.insert(out.end(), buf, buf + got);
    }
    gt::core::g_vfs.close(fd);
    return !out.empty();
}

// ---------------------------------------------------------------------------
// Loaders (guest HCode construction through EBOOT helpers)
// ---------------------------------------------------------------------------
struct LoadedCode {
    std::uint32_t code = 0;
    std::uint32_t root_inst = 0;
    std::string path;
};

void cleanup_reader(psprecomp::Runtime& rt, std::uint32_t reader) {
    if (!reader) return;
    const std::uint32_t symbols_begin = mem_u32(rt, reader + 0x1cu);
    const std::uint32_t symbols_end = mem_u32(rt, reader + 0x20u);
    const std::uint32_t symbols_cap = mem_u32(rt, reader + 0x24u);
    if (symbols_begin != 0) {
        guest_call(rt, kGtVectorDestroyStr, {symbols_begin, symbols_end}, nullptr, "vector_destroy_str");
        const std::uint32_t size = symbols_cap >= symbols_begin ? symbols_cap - symbols_begin : 0u;
        guest_call(rt, kGtFree, {symbols_begin, (size >> 2) << 2, 4u}, nullptr, "free symbols");
    }
    // gt_tree_fini(&reader->field_04, reader->tree_root)
    guest_call(rt, kGtTreeFini, {reader + 4u, mem_u32(rt, reader + 0x0cu)}, nullptr, "tree_fini");
    guest_call(rt, kGtHolderRelease, {reader}, nullptr, "release reader stream");
}

bool parse_stream_into_code(psprecomp::Runtime& rt, std::uint32_t out_slot,
                            std::uint32_t stream_slot, GuestScratch& scratch,
                            const std::string& path, LoadedCode* out) {
    std::uint32_t holder = scratch.alloc(4u);
    std::uint32_t tmp_holder = scratch.alloc(4u);
    std::uint32_t code_slot_holder = scratch.alloc(4u);
    std::uint32_t reader = scratch.alloc(0x30u);
    std::uint32_t header = scratch.alloc(0x10u);
    if (!holder || !tmp_holder || !code_slot_holder || !reader || !header) return false;

    // out_code_slot = nil
    guest_call(rt, kGtHolderCopy28c470, {out_slot, kGtHolderNullSlot}, nullptr, "init nil");
    const std::uint32_t stream = mem_u32(rt, stream_slot);
    if (stream == 0) return false;
    guest_call(rt, kAdhocReaderCtor, {reader, stream_slot}, nullptr, "reader_ctor");
    guest_call(rt, kAdhocStreamRead, {reader, header, 8u}, nullptr, "stream_read");
    if (!rt.memory().contains(header, 4u)) return false;
    const char sig[4] = {static_cast<char>(rt.memory().load8(header)),
                         static_cast<char>(rt.memory().load8(header + 1)),
                         static_cast<char>(rt.memory().load8(header + 2)),
                         static_cast<char>(rt.memory().load8(header + 3))};
    if (std::memcmp(sig, "ADCH", 4) != 0) {
        cleanup_reader(rt, reader);
        return false;
    }
    unsigned version = 0;
    for (std::uint32_t i = 4; i < 8; ++i) {
        const unsigned char ch = rt.memory().load8(header + i);
        if (ch < '0' || ch > '9') break;
        version = version * 10u + static_cast<unsigned>(ch - '0');
    }
    if (version > 8u) guest_call(rt, kAdhocReadSymbolTable, {reader}, nullptr, "read_symbol_table");
    const std::uint32_t code = guest_call_u32(rt, kGtAlloc, {0x34u, 4u}, "gt_alloc HCode");
    if (code == 0) {
        cleanup_reader(rt, reader);
        return false;
    }
    guest_call(rt, kAdhocHcodeCtor, {code, version}, nullptr, "hcode_ctor");
    mem_set32(rt, code_slot_holder, code);
    // Copy into a holder with correct refcounting, then assign out slot.
    guest_call(rt, kGtHolderCopyThunk2, {tmp_holder, code_slot_holder}, nullptr, "copy thunk2");
    if (out_slot != tmp_holder) {
        guest_call(rt, kGtHolderAssign, {out_slot, mem_u32(rt, tmp_holder)}, nullptr, "holder assign");
    }
    guest_call(rt, kGtHolderRelease, {tmp_holder}, nullptr, "release tmp holder");
    const std::uint32_t parsed_code = mem_u32(rt, out_slot);
    if (parsed_code == 0) {
        cleanup_reader(rt, reader);
        return false;
    }
    guest_call(rt, kAdhocCodeframeParse, {parsed_code, reader}, nullptr, "codeframe_parse");
    cleanup_reader(rt, reader);
    if (out) {
        out->code = parsed_code;
        out->root_inst = mem_u32(rt, parsed_code + 0x30u);
        out->path = path;
    }
    return true;
}

void destroy_stream(psprecomp::Runtime& rt, std::uint32_t stream_slot) {
    const std::uint32_t stream = mem_u32(rt, stream_slot);
    if (stream == 0) return;
    const std::uint32_t vtbl = mem_u32(rt, stream);
    if (vtbl != 0) {
        const std::uint32_t destroy = mem_u32(rt, vtbl + 0x11cu);
        if (destroy != 0) guest_call(rt, destroy, {stream}, nullptr, "stream destroy");
    }
    guest_call(rt, kGtHolderRelease, {stream_slot}, nullptr, "release stream");
}

bool parse_bytes_into_guest_code(psprecomp::Runtime& rt, const std::vector<std::uint8_t>& bytes,
                                 const std::string& path, LoadedCode* out) {
    const std::uint32_t size = static_cast<std::uint32_t>(bytes.size());
    const std::uint32_t mem = gt::core::user_mem_alloc(size + 24u, true, 16u, 16u);
    if (mem == 0) return false;
    rt.memory().store32(mem + 0u, size);
    rt.memory().store32(mem + 4u, size);
    rt.memory().store32(mem + 8u, 0xffffffffu);
    for (std::uint32_t i = 0; i < size; ++i)
        rt.memory().store8(mem + 12u + i, bytes[i]);
    rt.memory().store8(mem + 12u + size, 0u);
    const std::uint32_t chars = mem + 12u;
    GuestScratch scratch(rt);
    const std::uint32_t stream_slot = scratch.alloc(4u);
    const std::uint32_t out_slot = scratch.alloc(4u);
    const std::uint32_t source_slot = scratch.alloc(4u);
    if (!stream_slot || !out_slot || !source_slot) return false;
    mem_set32(rt, source_slot, chars);
    guest_call(rt, kGtStringStreamNew, {stream_slot, source_slot}, nullptr, "route stringstream_new");
    if (mem_u32(rt, stream_slot) == 0) return false;
    const bool ok = parse_stream_into_code(rt, out_slot, stream_slot, scratch, path, out);
    destroy_stream(rt, stream_slot);
    return ok;
}

void observe_loaded_module(RuntimeDispatchState& rs, const std::string& relative,
                           const std::uint8_t* data, std::uint32_t len) {
    if (!rs.rt) return;
    psprecomp::Runtime& rt = *rs.rt;
    const GttsModuleId rust_id = rs.next_rust_module_id++;
    const std::string path = (!relative.empty() && relative[0] == '/') ? relative : ("/" + relative);
    std::vector<std::uint8_t> bytes;
    if (data != nullptr && len != 0) bytes.assign(data, data + len);
    LoadedCode loaded;
    if (!parse_bytes_into_guest_code(rt, bytes, path, &loaded) || loaded.code == 0) {
        debug_log("route module parse failed for " + path);
        return;
    }
    std::uint32_t root_frame = 0xffffffffu;
    const std::uint32_t route_mod = gt::adhoc::gt_adhoc_route_guest_module(
        rt, loaded.code, "file", path.c_str(), nullptr, bytes.data(), bytes.size(), &root_frame);
    if (route_mod != 0xffffffffu && root_frame != 0xffffffffu) {
        rs.route_module_frames[rust_id] = root_frame;
        rs.guest_route_codes.push_back(loaded.code);
        debug_log("route module registered rust=" + std::to_string(rust_id) +
                  " path=" + path + " route=" + std::to_string(route_mod) +
                  "/" + std::to_string(root_frame));
    }
}

void handle_load_file(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    const std::uint32_t out_slot = ctx.gpr[4];
    const std::uint32_t path_slot = ctx.gpr[6];
    const std::string path = guest_string_slot(rt, path_slot);
    GuestScratch scratch(rt);
    const std::uint32_t stream_slot = scratch.alloc(4u);
    const std::uint32_t buffer = scratch.alloc(0x1010u);
    LoadedCode loaded;
    bool ok = false;
    if (stream_slot && buffer) {
        guest_call(rt, kGtFileStreamNew, {stream_slot, buffer}, nullptr, "filestream_new");
        const std::uint32_t stream = mem_u32(rt, stream_slot);
        if (stream != 0) {
            const std::uint32_t opened = guest_call_u32(rt, kGtFileStreamOpen, {stream, path_slot, 1u}, "filestream_open");
            if (opened != 0) {
                ok = parse_stream_into_code(rt, out_slot, stream_slot, scratch, path, &loaded);
            }
            destroy_stream(rt, stream_slot);
        }
    }
    if (ok && loaded.code != 0 && ensure_bridge(rt)) {
        if (std::getenv("GT_GTSS_NATIVE_PROBE") != nullptr) {
            static bool probed = false;
            if (!probed) { probed = true; debug_native_probe(rt); }
        }
        std::vector<std::uint8_t> bytes;
        if (read_file_bytes(path, bytes)) {
            RuntimeDispatchState& rs = runtime_state();
            GttsModuleId mod = -1;
            if (rs.bridge->load_module_bytes(bytes.data(), static_cast<std::uint32_t>(bytes.size()), &mod) == 0) {
                LoadedModuleInfo info;
                info.rust_module = mod;
                info.path = path;
                const std::uint32_t inst = loaded.root_inst;
                const std::uint32_t begin = inst ? mem_u32(rt, inst + 0x1cu) : 0u;
                const std::uint32_t end = inst ? mem_u32(rt, inst + 0x20u) : 0u;
                info.nins = begin && end >= begin ? (end - begin) / 4u : 0u;
                std::string source, name;
                if (inst) {
                    const std::uint32_t src_ptr = mem_u32(rt, inst + 0x28u);
                    const std::uint32_t name_ptr = mem_u32(rt, inst + 0x2cu);
                    if (src_ptr) source = guest_cow_string(rt, src_ptr);
                    if (name_ptr) name = guest_cow_string(rt, name_ptr);
                }
                const char* source_c = source.empty() ? "__no_file__" : source.c_str();
                const std::uint32_t line = inst ? mem_u32(rt, inst + 0x30u) : 0u;
                (void)source_c; (void)line;
                std::uint32_t root_frame = 0xffffffffu;
                info.route_module = gt::adhoc::gt_adhoc_route_guest_module(
                    rt, loaded.code, "file", path.c_str(), nullptr, bytes.data(), bytes.size(), &root_frame);
                info.route_frame = root_frame;
                if (root_frame != 0xffffffffu) {
                    rs.route_module_frames[info.rust_module] = root_frame;
                }
                rs.modules[loaded.code] = std::move(info);
                debug_log("load_file Rust module=" + std::to_string(mod) + " route_export=" +
                          std::to_string(rs.modules[loaded.code].route_module) + "/" +
                          std::to_string(rs.modules[loaded.code].route_frame) + " nins=" +
                          std::to_string(rs.modules[loaded.code].nins));
            } else {
                debug_log(std::string("bridge load_module_bytes failed: ") + rs.bridge->last_error_code());
            }
        } else {
            debug_log("load_file bytes read failed for " + path);
        }
    }
    debug_log(std::string("load_file path='") + path + "' ok=" + (ok ? "1" : "0") +
              (ok ? " code=" + hex32(loaded.code) : ""));
    ctx.gpr[2] = out_slot;
    ctx.pc = ctx.gpr[31];
}

void handle_load_string(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    const std::uint32_t out_slot = ctx.gpr[5];
    const std::uint32_t source = ctx.gpr[6];
    GuestScratch scratch(rt);
    const std::uint32_t stream_slot = scratch.alloc(4u);
    LoadedCode loaded;
    bool ok = false;
    if (stream_slot) {
        guest_call(rt, kGtStringStreamNew, {stream_slot, source}, nullptr, "stringstream_new");
        if (mem_u32(rt, stream_slot) != 0) {
            ok = parse_stream_into_code(rt, out_slot, stream_slot, scratch, "<string>", &loaded);
        }
        destroy_stream(rt, stream_slot);
    }
    debug_log(std::string("load_string ok=") + (ok ? "1" : "0") +
              (ok ? " code=" + hex32(loaded.code) : ""));
    ctx.gpr[2] = out_slot;
    ctx.pc = ctx.gpr[31];
}

// ---------------------------------------------------------------------------
// Thread construction (guest HThread layout, see rewrite/adhoc/thread_ctor.c)
// ---------------------------------------------------------------------------
void handle_thread_ctor(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    const std::uint32_t thread = ctx.gpr[4];
    if (thread != 0) {
        guest_call(rt, kGtHvalueBaseCtor, {thread}, nullptr, "hvalue_base_ctor");
        mem_set32(rt, thread + 0x00u, kGtThreadVtable);
        mem_set32(rt, thread + 0x14u, 0u);
        mem_set32(rt, thread + 0x18u, 0u);
        mem_set32(rt, thread + 0x1cu, 0u);
        mem_set32(rt, thread + 0x20u, guest_call_u32(rt, kGtThreadShared, {}, "thread_shared"));
        mem_set32(rt, thread + 0x24u, 0u);
        mem_set32(rt, thread + 0x28u, 0u);
        mem_set32(rt, thread + 0x2cu, 0u);
        mem_set32(rt, thread + 0x30u, 0u);
        mem_set32(rt, thread + 0x34u, 0u);
        mem_set32(rt, thread + 0x38u, 0u);
        mem_set32(rt, thread + 0x3cu, guest_call_u32(rt, kGtVstackNew, {0u, 0u, 0u, 1u}, "vstack_new"));
        mem_set32(rt, thread + 0x40u, 0u);
        mem_set32(rt, thread + 0x44u, 0u);
        mem_set32(rt, thread + 0x48u, 0u);
        guest_call(rt, kGtHolderInitEmpty, {thread + 0x4cu}, nullptr, "holder_init_empty result");
        mem_set32(rt, thread + 0x50u, 0u);
        guest_call(rt, kGtHolderCopy257ab8, {thread + 0x54u, kGtHolderNullSlot}, nullptr, "holder copy exception");
        mem_set32(rt, thread + 0x58u, rt.memory().load8(kGtDebugFlag));
        guest_call(rt, kGtVectorReserveCtrl, {thread + 0x24u, 10u}, nullptr, "vector_reserve_ctrl");
    }
    ctx.pc = ctx.gpr[31];
}

void handle_thread_new(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    const std::uint32_t out_slot = ctx.gpr[4];
    const std::uint32_t thread = guest_call_u32(rt, kGtAlloc, {0x5cu, 4u}, "gt_alloc HThread");
    if (thread != 0) {
        guest_call(rt, kGtHvalueBaseCtor, {thread}, nullptr, "hvalue_base_ctor");
        mem_set32(rt, thread + 0x00u, kGtThreadVtable);
        mem_set32(rt, thread + 0x14u, 0u);
        mem_set32(rt, thread + 0x18u, 0u);
        mem_set32(rt, thread + 0x1cu, 0u);
        mem_set32(rt, thread + 0x20u, guest_call_u32(rt, kGtThreadShared, {}, "thread_shared"));
        mem_set32(rt, thread + 0x24u, 0u);
        mem_set32(rt, thread + 0x28u, 0u);
        mem_set32(rt, thread + 0x2cu, 0u);
        mem_set32(rt, thread + 0x30u, 0u);
        mem_set32(rt, thread + 0x34u, 0u);
        mem_set32(rt, thread + 0x38u, 0u);
        mem_set32(rt, thread + 0x3cu, guest_call_u32(rt, kGtVstackNew, {0u, 0u, 0u, 1u}, "vstack_new"));
        mem_set32(rt, thread + 0x40u, 0u);
        mem_set32(rt, thread + 0x44u, 0u);
        mem_set32(rt, thread + 0x48u, 0u);
        guest_call(rt, kGtHolderInitEmpty, {thread + 0x4cu}, nullptr, "holder_init_empty result");
        mem_set32(rt, thread + 0x50u, 0u);
        guest_call(rt, kGtHolderCopy257ab8, {thread + 0x54u, kGtHolderNullSlot}, nullptr, "holder copy exception");
        mem_set32(rt, thread + 0x58u, rt.memory().load8(kGtDebugFlag));
        guest_call(rt, kGtVectorReserveCtrl, {thread + 0x24u, 10u}, nullptr, "vector_reserve_ctrl");
        GuestScratch scratch(rt);
        const std::uint32_t slot = scratch.alloc(4u);
        if (slot) {
            mem_set32(rt, slot, thread);
            guest_call(rt, kGtHolderCopy257ab8, {out_slot, slot}, nullptr, "thread_new holder copy");
        }
    }
    debug_log(std::string("thread_new thread=") + hex32(thread));
    ctx.pc = ctx.gpr[31];
}

std::uint32_t parse_trace_pc(const std::string& args) {
    const std::size_t pos = args.find("pc=");
    if (pos == std::string::npos) return 0u;
    return static_cast<std::uint32_t>(std::strtoul(args.c_str() + pos + 3, nullptr, 10));
}

std::uint32_t parse_trace_field(const std::string& args, const char* key) {
    const std::string pat = std::string(key) + "=";
    const std::size_t pos = args.find(pat);
    if (pos == std::string::npos) return 0u;
    return static_cast<std::uint32_t>(std::strtoul(args.c_str() + pos + pat.size(), nullptr, 10));
}

void handle_call_code(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    const std::uint32_t thread_ptr = ctx.gpr[4];
    const std::uint32_t code_slot = ctx.gpr[5];
    const std::uint32_t result_slot = ctx.gpr[6];
    const std::uint32_t argc = ctx.gpr[7];
    const std::uint32_t code = code_slot ? mem_u32(rt, code_slot) : 0u;
    RuntimeDispatchState& rs = runtime_state();
    auto mod_it = rs.modules.find(code);
    if (mod_it == rs.modules.end() || !ensure_bridge(rt)) {
        const std::string msg = "adhoc_vm gtts call_code: unknown HCode " + hex32(code);
        debug_log(msg);
        rt.stop(msg);
        ctx.pc = ctx.gpr[31];
        return;
    }
    std::uint32_t rust_thread = 0;
    const int32_t rc = rs.bridge->create_root_thread(mod_it->second.rust_module, argc, nullptr, &rust_thread);
    if (rc != 0) {
        const std::string msg = "adhoc_vm gtts call_code: create thread failed: " + rs.bridge->last_error_code();
        debug_log(msg);
        rt.stop(msg);
        ctx.pc = ctx.gpr[31];
        return;
    }
    GuestThreadInfo info;
    info.guest_thread = thread_ptr;
    info.rust_thread = rust_thread;
    info.result_slot = result_slot;
    info.code = code;
    info.route_frame = mod_it->second.route_frame;
    info.route_thread_id = rs.next_route_thread_id++;
    rs.threads[thread_ptr] = info;
    debug_log("call_code guest_thread=" + hex32(thread_ptr) + " code=" + hex32(code) +
              " rust_thread=" + std::to_string(rust_thread) + " result_slot=" + hex32(result_slot));
    ctx.gpr[2] = 0u;
    ctx.pc = ctx.gpr[31];
}

void handle_thread_run(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    const std::uint32_t thread_ptr = ctx.gpr[4];
    RuntimeDispatchState& rs = runtime_state();
    auto it = rs.threads.find(thread_ptr);
    if (it == rs.threads.end() || !ensure_bridge(rt)) {
        const std::string msg = "adhoc_vm gtts thread_run: unknown guest thread " + hex32(thread_ptr);
        debug_log(msg);
        rt.stop(msg);
        ctx.pc = ctx.gpr[31];
        return;
    }
    GuestThreadInfo& info = it->second;
    rs.bridge->clear_trace();
    gtts_adhoc::HValue result;
    int32_t state = 0;
    const int32_t rc = rs.bridge->run_thread(info.rust_thread, &result, &state);
    std::uint32_t route_pc = 0;
    std::uint32_t route_op = 0;
    bool have_route = false;
    for (const auto& rec : rs.bridge->trace()) {
        if (rec.kind != 1u) continue;
        const std::uint32_t pc = parse_trace_pc(rec.args);
        const std::uint32_t rust_mod = parse_trace_field(rec.args, "mod");
        const std::uint32_t rust_frame = parse_trace_field(rec.args, "frame");
        auto base_it = rs.route_module_frames.find(static_cast<GttsModuleId>(rust_mod));
        const std::uint32_t base_frame = base_it != rs.route_module_frames.end()
                                             ? base_it->second
                                             : info.route_frame;
        if (base_frame != 0xffffffffu) {
            gt::adhoc::gt_adhoc_route_vm_opcode(info.route_thread_id, base_frame + rust_frame, pc, rec.opcode);
        }
        route_pc = pc;
        route_op = rec.opcode;
        have_route = true;
    }
    if (rc != 0 || state == 5) {
        const std::string msg = "adhoc_vm gtts thread error: " + rs.bridge->last_error_code() +
                                " " + rs.bridge->last_error().message;
        debug_log(msg + (have_route ? " at pc=" + std::to_string(route_pc) + " op=" + std::to_string(route_op) : ""));
        rt.stop(msg);
        mem_set32(rt, thread_ptr + 0x50u, 5u);
        ctx.gpr[2] = 5u;
        ctx.pc = ctx.gpr[31];
        return;
    }
    debug_log("thread_run state=" + std::to_string(state) + (have_route ? " last_pc=" + std::to_string(route_pc) : ""));
    mem_set32(rt, thread_ptr + 0x50u, static_cast<std::uint32_t>(state));
    ctx.gpr[2] = static_cast<std::uint32_t>(state);
    ctx.pc = ctx.gpr[31];
}

std::vector<std::string> split_qualified(const std::string& name) {
    std::vector<std::string> out;
    std::size_t start = 0;
    while (start <= name.size()) {
        const std::size_t pos = name.find("::", start);
        const std::size_t end = pos == std::string::npos ? name.size() : pos;
        if (end > start) out.push_back(name.substr(start, end - start));
        if (pos == std::string::npos) break;
        start = pos + 2;
    }
    return out;
}

bool make_guest_symvec(psprecomp::Runtime& rt, GuestScratch& sc,
                       const std::vector<std::string>& names,
                       std::uint32_t* out_vec, std::uint32_t* out_sym_slots) {
    const std::size_t n = names.size();
    const std::uint32_t vec = sc.alloc(12u);
    const std::uint32_t sym_slots = sc.alloc(static_cast<std::uint32_t>(n * 4u));
    const std::uint32_t array = sc.alloc(static_cast<std::uint32_t>(n * 4u));
    if (!vec || !sym_slots || !array) return false;
    for (std::size_t i = 0; i < n; ++i) {
        const std::string& name = names[i];
        const std::uint32_t cstr = sc.alloc(static_cast<std::uint32_t>(name.size() + 1u));
        if (!cstr) return false;
        for (std::size_t k = 0; k <= name.size(); ++k)
            rt.memory().store8(cstr + static_cast<std::uint32_t>(k), static_cast<std::uint8_t>(name[k]));
        const std::uint32_t slot = sym_slots + static_cast<std::uint32_t>(i * 4u);
        guest_call(rt, G(0x00265b3cu), {slot, cstr}, nullptr, "symbol_from_cstr");
        mem_set32(rt, array + static_cast<std::uint32_t>(i * 4u), mem_u32(rt, slot));
    }
    mem_set32(rt, vec, array);
    mem_set32(rt, vec + 4u, array + static_cast<std::uint32_t>(n * 4u));
    mem_set32(rt, vec + 8u, array + static_cast<std::uint32_t>(n * 4u));
    if (out_vec) *out_vec = vec;
    if (out_sym_slots) *out_sym_slots = sym_slots;
    return true;
}

std::uint32_t guest_root_module(psprecomp::Runtime& rt) {
    GuestScratch sc(rt);
    const std::uint32_t sys_slot = sc.alloc(4u);
    if (!sys_slot) return 0;
    guest_call(rt, G(0x00299d14u), {sys_slot}, nullptr, "system_handle");
    const std::uint32_t sys = mem_u32(rt, sys_slot);
    if (!sys) return 0;
    const std::uint32_t root_slot_ptr = guest_call_u32(rt, G(0x00297cb0u), {sys}, "root_module_slot");
    return root_slot_ptr ? mem_u32(rt, root_slot_ptr) : 0u;
}

std::uint32_t guest_native_module_scope(psprecomp::Runtime& rt, RuntimeDispatchState& rs,
                                        const std::string& module_name) {
    const std::vector<std::string> comps = split_qualified(module_name);
    const std::string base = comps.empty() ? module_name : comps.back();
    if (base.empty()) return 0;
    auto cached = rs.guest_native_modules.find(base);
    if (cached != rs.guest_native_modules.end()) return cached->second;
    const std::uint32_t root = guest_root_module(rt);
    if (!root) return 0;
    GuestScratch sc(rt);
    std::uint32_t vec = 0, syms = 0;
    if (!make_guest_symvec(rt, sc, {"main", base, "main::" + base}, &vec, &syms)) return 0;
    const std::uint32_t module_slot = sc.alloc(4u);
    const std::uint32_t body_slot = sc.alloc(4u);
    const std::uint32_t nil_slot = sc.alloc(4u);
    if (!module_slot || !body_slot || !nil_slot) return 0;
    guest_call(rt, G(0x00259438u), {module_slot}, nullptr, "module nil");
    guest_call(rt, G(0x00272ab4u), {body_slot, kGtHolderNullSlot}, nullptr, "body null");
    guest_call(rt, G(0x00272aa0u), {nil_slot}, nullptr, "nil empty");
    guest_call(rt, G(0x0027bd4cu), {root, module_slot, vec}, nullptr, "module_object_define");
    const std::uint32_t module = mem_u32(rt, module_slot);
    if (!module) return 0;
    const std::uint32_t vtbl = mem_u32(rt, module);
    const std::uint32_t value_1c = vtbl ? mem_u32(rt, vtbl + 0x1cu) : 0u;
    if (value_1c) guest_call(rt, value_1c, {module, body_slot, nil_slot}, nullptr, "module value_1c");
    const std::uint32_t body = mem_u32(rt, body_slot);
    if (!body) return 0;
    const std::uint32_t cstr = sc.alloc(static_cast<std::uint32_t>(base.size() + 1u));
    const std::uint32_t tmp = sc.alloc(16u);
    const std::uint32_t str_slot = sc.alloc(4u);
    if (!cstr || !tmp || !str_slot) return 0;
    for (std::size_t i = 0; i <= base.size(); ++i)
        rt.memory().store8(cstr + static_cast<std::uint32_t>(i), static_cast<std::uint8_t>(base[i]));
    guest_call(rt, G(0x00381eb8u), {str_slot, cstr, tmp}, nullptr, "string_from_cstr");
    const std::uint32_t status = guest_call_u32(rt, G(0x002780f8u), {body, str_slot}, "hmodule_find_qualified");
    debug_log("native module '" + base + "' scope=" + hex32(body) + " require_status=" + hex32(status));
    if (!status) return 0;
    rs.guest_native_modules[base] = body;
    return body;
}

std::uint32_t guest_unwrap_module_value(psprecomp::Runtime& rt, std::uint32_t obj) {
    if (!obj || mem_u32(rt, obj) != G(0x004d00c8u)) return obj;
    GuestScratch sc(rt);
    const std::uint32_t body_slot = sc.alloc(4u);
    const std::uint32_t nil_slot = sc.alloc(4u);
    if (!body_slot || !nil_slot) return obj;
    guest_call(rt, G(0x00272ab4u), {body_slot, kGtHolderNullSlot}, nullptr, "body null");
    guest_call(rt, G(0x00272aa0u), {nil_slot}, nullptr, "nil empty");
    const std::uint32_t vtbl = mem_u32(rt, obj);
    const std::uint32_t value_1c = vtbl ? mem_u32(rt, vtbl + 0x1cu) : 0u;
    if (!value_1c) return obj;
    guest_call(rt, value_1c, {obj, body_slot, nil_slot}, nullptr, "module value_1c");
    const std::uint32_t body = mem_u32(rt, body_slot);
    return body ? body : obj;
}

std::uint32_t guest_unwrap_member_value(psprecomp::Runtime& rt, std::uint32_t obj) {
    if (!obj) return 0;
    const std::uint32_t vtbl = mem_u32(rt, obj);
    if (vtbl != G(0x004d00c8u) && vtbl != G(0x004d03d8u)) return obj;
    GuestScratch sc(rt);
    const std::uint32_t out_slot = sc.alloc(4u);
    const std::uint32_t nil_slot = sc.alloc(4u);
    if (!out_slot || !nil_slot) return obj;
    mem_set32(rt, out_slot, 0u);
    guest_call(rt, G(0x00272ab4u), {out_slot, kGtHolderNullSlot}, nullptr, "value null");
    guest_call(rt, G(0x00272aa0u), {nil_slot}, nullptr, "nil empty");
    const std::uint32_t value_1c = mem_u32(rt, vtbl + 0x1cu);
    if (!value_1c) return obj;
    guest_call(rt, value_1c, {obj, out_slot, nil_slot}, nullptr, "member value_1c");
    const std::uint32_t value = mem_u32(rt, out_slot);
    debug_log("unwrap member obj=" + hex32(obj) + " vtbl=" + hex32(vtbl) +
              " -> " + hex32(value));
    return value ? value : obj;
}

std::uint32_t guest_lookup_member(psprecomp::Runtime& rt, std::uint32_t scope,
                                  const std::string& member) {
    scope = guest_unwrap_module_value(rt, scope);
    GuestScratch sc(rt);
    std::uint32_t vec = 0, syms = 0;
    if (!make_guest_symvec(rt, sc, {member}, &vec, &syms)) return 0;
    const std::uint32_t out2 = sc.alloc(4u);
    const std::uint32_t temp = sc.alloc(4u);
    if (!out2 || !temp) return 0;
    mem_set32(rt, out2, 0u);
    mem_set32(rt, temp, 0u);
    const std::uint32_t holder = sc.alloc(4u);
    if (holder) {
        guest_call(rt, G(0x00259438u), {holder}, nullptr, "holder nil");
        guest_call(rt, G(0x00273148u), {scope, holder, vec}, nullptr, "gt_find_method");
        const std::uint32_t hold = mem_u32(rt, holder);
        if (hold) {
            const std::uint32_t vtbl = mem_u32(rt, hold);
            if (vtbl == G(0x004d05c8u) || vtbl == G(0x004d0658u)) {
                debug_log("find_method native wrapper '" + member + "' scope=" + hex32(scope) +
                          " hold=" + hex32(hold) + " vtbl=" + hex32(vtbl));
                return hold;
            }
            const std::uint32_t fn = vtbl ? mem_u32(rt, vtbl + 0x1cu) : 0u;
            const std::uint32_t val_slot = sc.alloc(4u);
            if (val_slot) {
                mem_set32(rt, val_slot, hold);
                if (fn) guest_call(rt, fn, {hold, val_slot, val_slot}, nullptr, "value_1c");
                std::uint32_t value = mem_u32(rt, val_slot);
                if (!value) value = hold;
                debug_log("find_method member '" + member + "' scope=" + hex32(scope) +
                          " hold=" + hex32(hold) + " hold_vtbl=" + hex32(mem_u32(rt, hold)) +
                          " value=" + hex32(value) + " value_vtbl=" + hex32(mem_u32(rt, value)));
                return guest_unwrap_member_value(rt, value);
            }
        }
    }
    [&]() {
        // HModule member container path (module scope, not a class object).
        guest_call(rt, G(0x00279a34u), {out2, scope, temp, vec}, nullptr, "gt_hmodule_find_member");
    }();
    const std::uint32_t found = guest_unwrap_member_value(rt, mem_u32(rt, temp));
    debug_log("lookup_member '" + member + "' scope=" + hex32(scope) +
              " out2=" + hex32(mem_u32(rt, out2)) + " temp=" + hex32(mem_u32(rt, temp)) +
              " -> " + hex32(found));
    return found;
}

std::uint32_t guest_string_from_text(psprecomp::Runtime& rt, GuestScratch& sc,
                                     const char* text, std::uint32_t len) {
    const std::uint32_t cstr = sc.alloc(len + 1u);
    const std::uint32_t tmp = sc.alloc(16u);
    const std::uint32_t str_slot = sc.alloc(4u);
    const std::uint32_t obj_slot = sc.alloc(4u);
    if (!cstr || !tmp || !str_slot || !obj_slot) return 0;
    for (std::uint32_t i = 0; i < len; ++i)
        rt.memory().store8(cstr + i, static_cast<std::uint8_t>(text ? text[i] : 0));
    rt.memory().store8(cstr + len, 0u);
    guest_call(rt, G(0x00381eb8u), {str_slot, cstr, tmp}, nullptr, "string_from_cstr");
    mem_set32(rt, obj_slot, 0u);
    guest_call(rt, G(0x002692d4u), {obj_slot, str_slot}, nullptr, "new_string_object");
    return mem_u32(rt, obj_slot);
}

std::uint32_t guest_value_from_scalar(psprecomp::Runtime& rt, GuestScratch& sc,
                                      std::uint32_t tag, std::uint64_t bits,
                                      const char* text, std::uint32_t text_len);
std::uint32_t guest_value_from_gtts(psprecomp::Runtime& rt, RuntimeDispatchState& rs,
                                    const gtts_adhoc::GttsBridge& bridge,
                                    const GttsValue& value, GuestScratch& sc);

std::uint32_t guest_value_from_scalar(psprecomp::Runtime& rt, GuestScratch& sc,
                                      std::uint32_t tag, std::uint64_t bits,
                                      const char* text, std::uint32_t text_len) {
    const std::uint32_t slot = sc.alloc(4u);
    if (!slot) return 0;
    mem_set32(rt, slot, 0u);
    switch (tag) {
        case gtts_adhoc::HV_INT:
            guest_call(rt, G(0x00281b1cu), {slot, static_cast<std::uint32_t>(bits)}, nullptr, "value_new_int");
            return mem_u32(rt, slot);
        case gtts_adhoc::HV_BOOL:
            guest_call(rt, G(0x00293a6cu), {slot, static_cast<std::uint32_t>(bits != 0)}, nullptr, "value_new_bool");
            return mem_u32(rt, slot);
        case gtts_adhoc::HV_STRING:
        case gtts_adhoc::HV_SYMBOL:
            return guest_string_from_text(rt, sc, text, text_len);
        default:
            return 0;
    }
}

std::uint32_t guest_value_from_gtts(psprecomp::Runtime& rt, RuntimeDispatchState& rs,
                                    const gtts_adhoc::GttsBridge& bridge,
                                    const GttsValue& value, GuestScratch& sc) {
    GttsVm* vm = bridge.vm();
    switch (value.tag) {
        case GTTS_VALUE_NIL:
        case GTTS_VALUE_VOID:
            return 0;
        case GTTS_VALUE_BOOL:
            return guest_value_from_scalar(rt, sc, gtts_adhoc::HV_BOOL, value.bits, nullptr, 0);
        case GTTS_VALUE_INT:
        case GTTS_VALUE_UINT:
            return guest_value_from_scalar(rt, sc, gtts_adhoc::HV_INT, value.bits, nullptr, 0);
        case GTTS_VALUE_STRING:
        case GTTS_VALUE_SYMBOL:
            return guest_value_from_scalar(rt, sc, gtts_adhoc::HV_STRING, 0,
                                           value.string_ptr, value.string_len);
        case GTTS_VALUE_OBJECT: {
            auto mapped = rs.rust_to_guest_objects.find(value.object);
            if (mapped != rs.rust_to_guest_objects.end()) return mapped->second;
            std::uint32_t kind = 0;
            GttsError err{};
            if (gtts_vm_object_kind(vm, value.object, &kind, &err) != 0) return 0;
            if (kind == 1) {
                std::uint32_t count = 0;
                if (gtts_vm_object_array_count(vm, value.object, &count, &err) != 0) return 0;
                const std::uint32_t arr_slot = sc.alloc(4u);
                if (!arr_slot) return 0;
                mem_set32(rt, arr_slot, 0u);
                guest_call(rt, G(0x00294a70u), {arr_slot}, nullptr, "array_holder_new_empty");
                const std::uint32_t arr = mem_u32(rt, arr_slot);
                if (!arr) return 0;
                const std::uint32_t vtbl = mem_u32(rt, arr);
                const std::uint32_t set_fn = vtbl ? mem_u32(rt, vtbl + 0x88u) : 0u;
                if (!set_fn) return 0;
                for (std::uint32_t i = 0; i < count; ++i) {
                    GttsValue elem{};
                    if (gtts_vm_object_array_get(vm, value.object, i, &elem, &err) != 0) return 0;
                    const std::uint32_t v = guest_value_from_gtts(rt, rs, bridge, elem, sc);
                    const std::uint32_t vslot = sc.alloc(4u);
                    if (!vslot) return 0;
                    mem_set32(rt, vslot, v);
                    const std::uint32_t a[3] = {arr, i, vslot};
                    guest_call_raw(rt, set_fn, a, 3, nullptr, "array_set");
                }
                return arr;
            }
            if (kind == 8 || kind == 11) {
                std::uint32_t native_id = 0;
                std::int32_t bound = 0;
                GttsError nerr{};
                if (gtts_vm_object_native_id(vm, value.object, &native_id, &bound, &nerr) == 0) {
                    auto target = rs.guest_native_targets.find(native_id);
                    if (target != rs.guest_native_targets.end()) {
                        return target->second.guest_obj;
                    }
                }
            }
            return 0;
        }
        default:
            return 0;
    }
}

std::uint32_t guest_value_from_hobject(psprecomp::Runtime& rt, RuntimeDispatchState& rs,
                                       const gtts_adhoc::GttsBridge& bridge,
                                       gtts_adhoc::HObject* node, GuestScratch& sc) {
    if (node == nullptr) return 0;
    if (node->value.tag == gtts_adhoc::HV_OBJECT &&
        (node->value.object != nullptr || node->token != 0)) {
        GttsValue gv{};
        gv.tag = GTTS_VALUE_OBJECT;
        gv.object = node->token != 0 ? node->token : node->value.object->token;
        return guest_value_from_gtts(rt, rs, bridge, gv, sc);
    }
    return guest_value_from_scalar(rt, sc, node->value.tag, node->value.bits,
                                   node->value.string_ptr, node->value.string_len);
}

bool guest_value_to_gtts(psprecomp::Runtime& rt, RuntimeDispatchState& rs,
                         gtts_adhoc::GttsBridge& bridge, std::uint32_t obj,
                         GttsValue* out) {
    GttsVm* vm = bridge.vm();
    GttsError err{};
    if (!obj) {
        *out = GttsValue{};
        return true;
    }
    const std::uint32_t vtbl = mem_u32(rt, obj);
    if (vtbl == G(0x004b3328u)) {
        const std::uint32_t sp = mem_u32(rt, obj + 0x14u);
        const std::string text = sp ? guest_cow_string(rt, sp) : std::string();
        return gtts_vm_value_new_string(vm, text.data(), static_cast<std::uint32_t>(text.size()),
                                        out, &err) == 0;
    }
    if (vtbl == G(0x004b4578u)) {
        const auto value = static_cast<std::int32_t>(mem_u32(rt, obj + 0x14u));
        gtts_vm_value_new_int(out, value);
        return true;
    }
    if (vtbl == G(0x004b8c00u)) {
        const auto value = rt.memory().contains(obj + 0x14u, 1u) &&
                           rt.memory().load8(obj + 0x14u) != 0;
        gtts_vm_value_new_bool(out, value ? 1 : 0);
        return true;
    }
    if (vtbl == G(0x004b7f20u)) {
        const std::uint32_t bits = mem_u32(rt, obj + 0x14u);
        float f = 0.0f;
        std::memcpy(&f, &bits, sizeof(f));
        gtts_vm_value_new_float(out, f);
        return true;
    }
    const std::uint32_t has_array = vtbl ? mem_u32(rt, vtbl + 0x78u) : 0u;
    if (has_array) {
        std::uint32_t hv = 0;
        const std::uint32_t a[1] = {obj};
        if (!guest_call_raw(rt, has_array, a, 1, &hv, "has_array") || hv == 0) goto not_array;
        const std::uint32_t count_fn = mem_u32(rt, vtbl + 0x7cu);
        const std::uint32_t get_fn = mem_u32(rt, vtbl + 0x84u);
        std::uint32_t count = 0;
        if (!count_fn || !guest_call_raw(rt, count_fn, a, 1, &count, "array_count")) goto not_array;
        if (gtts_vm_new_array(vm, out, &err) != 0) return false;
        for (std::uint32_t i = 0; i < count; ++i) {
            GuestScratch sc(rt);
            const std::uint32_t elem_slot = sc.alloc(4u);
            if (!elem_slot) return false;
            mem_set32(rt, elem_slot, 0u);
            const std::uint32_t ga[3] = {elem_slot, obj, i};
            if (!get_fn || !guest_call_raw(rt, get_fn, ga, 3, nullptr, "array_get")) return false;
            const std::uint32_t elem_obj = mem_u32(rt, elem_slot);
            GttsValue elem{};
            if (!guest_value_to_gtts(rt, rs, bridge, elem_obj, &elem)) return false;
            if (gtts_vm_object_array_push(vm, out->object, &elem, &err) != 0) return false;
        }
        return true;
    }
not_array:
    {
        char name[64];
        std::snprintf(name, sizeof(name), "@guest:0x%08x", obj);
        if (gtts_vm_new_object(vm, name, out, &err) != 0) return false;
        rs.rust_to_guest_objects[out->object] = obj;
        return true;
    }
}

bool resolve_runtime_native(RuntimeDispatchState& rs, const std::string& name, GttsNativeId* out_id) {
    if (!out_id || !rs.rt || !rs.bridge) return false;
    auto cached = rs.guest_native_names.find(name);
    if (cached != rs.guest_native_names.end()) {
        *out_id = cached->second;
        return true;
    }
    psprecomp::Runtime& rt = *rs.rt;
    std::vector<std::string> comps = split_qualified(name);
    if (comps.empty()) return false;
    std::uint32_t obj = 0;
    GuestNativeKind kind = GuestNativeKind::Module;
    if (comps.front().rfind("@guest:", 0) == 0) {
        // Instance method namespace encoded in the Rust object's class_name.
        const std::uint32_t inst = static_cast<std::uint32_t>(
            std::strtoul(comps.front().c_str() + 7, nullptr, 16));
        if (!inst) return false;
        obj = inst;
        for (std::size_t i = 1; i < comps.size(); ++i) {
            obj = guest_lookup_member(rt, obj, comps[i]);
            if (!obj) return false;
        }
        kind = GuestNativeKind::Method;
    } else if (comps.size() == 1) {
        obj = guest_native_module_scope(rt, rs, comps[0]);
        if (!obj) return false;
        kind = GuestNativeKind::Module;
    } else {
        obj = guest_native_module_scope(rt, rs, comps[0]);
        if (!obj) return false;
        for (std::size_t i = 1; i < comps.size(); ++i) {
            const std::uint32_t next = guest_lookup_member(rt, obj, comps[i]);
            if (!next) {
                debug_log("native resolve failed: " + name + " at component " + comps[i]);
                return false;
            }
            debug_log("native component '" + comps[i] + "' obj=" + hex32(next) +
                      " vtbl=" + hex32(mem_u32(rt, next)) + " str='" +
                      debug_object_string(rt, next) + "'");
            obj = next;
        }
        const std::uint32_t vtbl = mem_u32(rt, obj);
        if (vtbl == G(0x004d0658u)) kind = GuestNativeKind::Static;
        else if (vtbl == G(0x004d05c8u)) kind = GuestNativeKind::Method;
        else if (vtbl == G(0x004b2fe0u) || vtbl == G(0x004d03d8u)) kind = GuestNativeKind::ClassConstructor;
        else if (vtbl == G(0x004d00c8u)) kind = GuestNativeKind::Module;
        else kind = GuestNativeKind::Static;
    }
    GuestNativeTarget target;
    target.kind = kind;
    target.guest_obj = obj;
    target.name = name;
    if (kind == GuestNativeKind::Static || kind == GuestNativeKind::Method) {
        const std::uint32_t vtbl = mem_u32(rt, obj);
        target.fn = vtbl ? mem_u32(rt, obj + 0x14u) : 0u;
    } else if (kind == GuestNativeKind::ClassConstructor) {
        const std::uint32_t vtbl = mem_u32(rt, obj);
        target.fn = vtbl ? mem_u32(rt, vtbl + 0xd0u) : 0u;
    }
    const GttsNativeId id = rs.next_guest_native_id++;
    target.name = name;
    rs.guest_native_targets[id] = target;
    if (!rs.bridge->register_native(name.c_str(), id, guest_native_entry)) return false;
    rs.guest_native_names[name] = id;
    debug_log("native resolve '" + name + "' id=" + std::to_string(id) +
              " kind=" + std::to_string(static_cast<int>(kind)) +
              " obj=" + hex32(obj) + " vtbl=" + hex32(mem_u32(rt, obj)) +
              " fn=" + hex32(target.fn) + " str='" + debug_object_string(rt, obj) + "'");
    *out_id = id;
    return true;
}

void guest_native_entry(gtts_adhoc::HValue* out, gtts_adhoc::NativeContext* ctx,
                        int argc, gtts_adhoc::HObject** argv) {
    if (!out || !ctx || !ctx->bridge) return;
    RuntimeDispatchState& rs = runtime_state();
    if (!rs.rt) return;
    auto it = rs.guest_native_targets.find(ctx->native_id);
    if (it == rs.guest_native_targets.end()) {
        ctx->set_error("NO_NATIVE_TARGET", "unknown guest native target");
        *out = gtts_adhoc::HValue{};
        return;
    }
    const GuestNativeTarget target = it->second;
    if (target.kind == GuestNativeKind::Module) {
        *out = gtts_adhoc::HValue{};
        return;
    }
    psprecomp::Runtime& rt = *rs.rt;
    GuestScratch sc(rt);
    const std::uint32_t res_slot = sc.alloc(4u);
    const std::uint32_t argv_slot = sc.alloc(static_cast<std::uint32_t>(std::max(1, argc) * 4));
    if (!res_slot || !argv_slot) {
        ctx->set_error("SCRATCH", "guest native scratch exhausted");
        return;
    }
    {
        // EBOOT's Module.load sets the per-thread script directory (0x258c14 ->
        // 0x29ff44) while a module runs; REQUIRE inside the Rust VM bypasses that
        // guest loader, so mirror it from the current Rust frame source path.
        char source_buf[512] = {};
        std::uint32_t source_len = 0;
        GttsError serr{};
        if (ctx->bridge->vm() != nullptr &&
            gtts_vm_thread_source(ctx->bridge->vm(), ctx->thread_id, source_buf,
                                 sizeof(source_buf) - 1u, &source_len, &serr) == 0 &&
            source_len > 0) {
            const std::string src(source_buf, source_len);
            const std::size_t slash = src.find_last_of("/\\");
            if (slash != std::string::npos) {
                const std::string dir = src.substr(0, slash + 1u);
                const std::uint32_t cstr = sc.alloc(static_cast<std::uint32_t>(dir.size() + 1u));
                const std::uint32_t tmp = sc.alloc(16u);
                const std::uint32_t str_slot = sc.alloc(4u);
                if (cstr && tmp && str_slot) {
                    for (std::size_t i = 0; i < dir.size(); ++i)
                        rt.memory().store8(cstr + static_cast<std::uint32_t>(i),
                                           static_cast<std::uint8_t>(dir[i]));
                    rt.memory().store8(cstr + static_cast<std::uint32_t>(dir.size()), 0u);
                    guest_call(rt, G(0x00381eb8u), {str_slot, cstr, tmp}, nullptr, "string_from_cstr");
                    guest_call(rt, G(0x00258c14u), {str_slot}, nullptr, "set script dir");
                }
            }
        }
    }
    mem_set32(rt, res_slot, 0u);
    for (int i = 0; i < argc; ++i) {
        const std::uint32_t gv = guest_value_from_hobject(rt, rs, *ctx->bridge, argv[i], sc);
        mem_set32(rt, argv_slot + static_cast<std::uint32_t>(i * 4), gv);
    }
    if (target.kind == GuestNativeKind::ClassConstructor) {
        // HClass::call (0x273cec) constructs an instance via the shared
        // gt_class_define_object (0x273c54): (class_meta, out_slot, name_sym, argc, argv).
        const std::uint32_t call_args[5] = {
            target.guest_obj, res_slot, G(0x004f2f34u),
            static_cast<std::uint32_t>(argc), argv_slot
        };
        std::uint32_t v0 = 0;
        if (!guest_call_raw(rt, G(0x00273c54u), call_args, 5, &v0, "native ctor")) {
            ctx->set_error("CTOR_FAILED", "guest native constructor failed");
            return;
        }
        debug_log("ctor '" + target.name + "' class=" + hex32(target.guest_obj) +
                  " res=" + hex32(mem_u32(rt, res_slot)) + " vtbl=" +
                  hex32(mem_u32(rt, mem_u32(rt, res_slot))));
    } else {
        if (!target.fn) {
            ctx->set_error("NO_FN", "native target has no function");
            return;
        }
        if (target.kind == GuestNativeKind::Method) {
            // Rust BoundNative prepends the receiver value as argc argument 0.
            const std::uint32_t self_ptr = argc > 0 ? mem_u32(rt, argv_slot) : 0u;
            const std::uint32_t self_slot = sc.alloc(4u);
            if (!self_slot) {
                ctx->set_error("SCRATCH", "guest native self scratch exhausted");
                return;
            }
            mem_set32(rt, self_slot, self_ptr);
            const int call_argc = argc > 0 ? argc - 1 : 0;
            const std::uint32_t fn_args[4] = {
                res_slot, self_slot, static_cast<std::uint32_t>(call_argc),
                argv_slot + 4u
            };
            std::uint32_t v0 = 0;
            if (!guest_call_raw(rt, target.fn, fn_args, 4, &v0, "native method")) {
                ctx->set_error("NATIVE_FAILED", "guest native method call failed");
                return;
            }
        } else {
            const std::uint32_t fn_args[4] = {res_slot, 0u, static_cast<std::uint32_t>(argc), argv_slot};
            std::uint32_t v0 = 0;
            if (!guest_call_raw(rt, target.fn, fn_args, 4, &v0, "native static")) {
                ctx->set_error("NATIVE_FAILED", "guest native call failed");
                return;
            }
        }
    }
    GttsValue result{};
    if (!guest_value_to_gtts(rt, rs, *ctx->bridge, mem_u32(rt, res_slot), &result)) {
        ctx->set_error("RESULT", "guest native result conversion failed");
        return;
    }
    if (target.name == "pdistd::GetArgs" && result.tag == GTTS_VALUE_OBJECT) {
        std::uint32_t count = 0;
        GttsError derr{};
        gtts_vm_object_array_count(ctx->bridge->vm(), result.object, &count, &derr);
        debug_log("GetArgs rust array count=" + std::to_string(count));
    }
    *out = gtts_adhoc::HValue{};
    if (result.tag == GTTS_VALUE_OBJECT) {
        out->tag = gtts_adhoc::HV_OBJECT;
        out->bits = result.object;
        out->object = nullptr;
    } else if (result.tag == GTTS_VALUE_STRING || result.tag == GTTS_VALUE_SYMBOL) {
        out->tag = static_cast<std::uint32_t>(result.tag);
        out->bits = result.bits;
        out->string_ptr = result.string_ptr;
        out->string_len = result.string_len;
    } else {
        out->tag = static_cast<std::uint32_t>(result.tag);
        out->bits = result.bits;
    }
}

void handle_unsupported(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx, const char* entry) {
    const std::string msg = std::string("adhoc_vm runtime dispatch not implemented: ") + entry;
    debug_log(msg);
    rt.stop(msg);
    ctx.pc = ctx.gpr[31];
}

}  // namespace

static int dispatch_entry(const char* entry_id, psprecomp::Runtime* rt,
                          psprecomp::AllegrexContext* ctx);

extern "C" int gt_adhoc_runtime_prologue(psprecomp::Runtime* rt,
                                         psprecomp::AllegrexContext* ctx,
                                         std::uint32_t pc) {
    if (!rt || !ctx) return 0;
    const gt::adhoc::VmEntryPoint* entry = gt::adhoc::find_entry_by_runtime_address(pc);
    if (entry == nullptr) return 0;
    // The raw prologue runs inside a generated unit before its prologue.  Returning
    // true unwinds that unit after the handler set ctx->pc to the return address.
    (void)dispatch_entry(entry->id, rt, ctx);
    return 1;
}

extern "C" int gt_adhoc_runtime_dispatch(const char* entry_id, psprecomp::Runtime* rt,
                                         psprecomp::AllegrexContext* ctx) {
    return dispatch_entry(entry_id, rt, ctx);
}

std::string debug_object_string(psprecomp::Runtime& rt, std::uint32_t obj) {
    if (!obj || !rt.memory().contains(obj, 4u)) return "<null>";
    const std::uint32_t vtbl = mem_u32(rt, obj);
    if (!vtbl || !rt.memory().contains(vtbl + 0x0cu, 4u)) return "<novtbl>";
    const std::uint32_t fn = mem_u32(rt, vtbl + 0x0cu);
    if (!fn) return "<nofn>";
    GuestScratch scratch(rt);
    const std::uint32_t out_slot = scratch.alloc(4u);
    if (!out_slot) return "<noscratch>";
    guest_call(rt, fn, {out_slot, obj}, nullptr, "to_string");
    const std::uint32_t text = mem_u32(rt, out_slot);
    return guest_cow_string(rt, text);
}

std::uint32_t guest_attr_eval(psprecomp::Runtime& rt, std::uint32_t obj, const char* name) {
    GuestScratch scratch(rt);
    const std::uint32_t cstr = scratch.alloc(128u);
    const std::uint32_t sym_slot = scratch.alloc(4u);
    const std::uint32_t sym_array = scratch.alloc(4u);
    const std::uint32_t vec = scratch.alloc(12u);
    const std::uint32_t holder = scratch.alloc(4u);
    const std::uint32_t val_slot = scratch.alloc(4u);
    if (!cstr || !sym_slot || !sym_array || !vec || !holder || !val_slot) return 0;
    const std::size_t n = std::strlen(name);
    for (std::size_t i = 0; i < n; ++i) rt.memory().store8(cstr + static_cast<std::uint32_t>(i), static_cast<std::uint8_t>(name[i]));
    rt.memory().store8(cstr + static_cast<std::uint32_t>(n), 0u);
    guest_call(rt, G(0x00265b3cu), {sym_slot, cstr}, nullptr, "symbol_from_cstr");
    const std::uint32_t sym = mem_u32(rt, sym_slot);
    mem_set32(rt, sym_array, sym);
    mem_set32(rt, vec, sym_array);
    mem_set32(rt, vec + 4u, sym_array + 4u);
    mem_set32(rt, vec + 8u, sym_array + 4u);
    guest_call(rt, G(0x00259438u), {holder}, nullptr, "holder_init_nil");
    guest_call(rt, G(0x00273148u), {obj, holder, vec}, nullptr, "gt_find_method");
    const std::uint32_t hold = mem_u32(rt, holder);
    mem_set32(rt, val_slot, obj);
    if (hold != 0) {
        const std::uint32_t vtbl = mem_u32(rt, hold);
        const std::uint32_t fn = vtbl ? mem_u32(rt, vtbl + 0x1cu) : 0u;
        if (fn) guest_call(rt, fn, {hold, val_slot, val_slot}, nullptr, "value_1c");
    }
    const std::uint32_t result = mem_u32(rt, val_slot);
    // Debug helper: keep result alive (the VM stack would own it normally).
    if (hold != 0 && hold != result) guest_call(rt, G(0x002579ecu), {holder}, nullptr, "release holder");
    guest_call(rt, G(0x00265d68u), {sym_slot}, nullptr, "symbol_release");
    return result;
}

void debug_scope_lookup(psprecomp::Runtime& rt, std::uint32_t scope, const char* name);
void debug_native_probe(psprecomp::Runtime& rt) {
    GuestScratch sc(rt);
    const std::uint32_t sys_slot = sc.alloc(4u);
    if (!sys_slot) return;
    guest_call(rt, G(0x00299d14u), {sys_slot}, nullptr, "system_handle");
    const std::uint32_t sys = mem_u32(rt, sys_slot);
    const std::uint32_t root_slot_ptr = sys ? guest_call_u32(rt, G(0x00297cb0u), {sys}, "root_module_slot") : 0u;
    const std::uint32_t root = root_slot_ptr ? mem_u32(rt, root_slot_ptr) : 0u;
    debug_log("native_probe sys=" + hex32(sys) + " root=" + hex32(root) +
              " str='" + debug_object_string(rt, root) + "'");
    if (!root) return;
    for (const char* name : {"pdistd", "pdiext", "menu", "gtengine", "pdiapp", "main"}) {
        debug_scope_lookup(rt, root, name);
    }
    debug_module_define_test(rt, root);
}

void debug_module_define_test(psprecomp::Runtime& rt, std::uint32_t scope) {
    GuestScratch sc(rt);
    auto make_symvec = [&](std::initializer_list<const char*> names, std::uint32_t& vec, std::uint32_t& sym_slots) -> bool {
        const std::size_t n = names.size();
        vec = sc.alloc(12u);
        sym_slots = sc.alloc(static_cast<std::uint32_t>(n * 4u));
        std::uint32_t array = sc.alloc(static_cast<std::uint32_t>(n * 4u));
        if (!vec || !sym_slots || !array) return false;
        std::size_t i = 0;
        for (const char* name : names) {
            const std::uint32_t cstr = sc.alloc(static_cast<std::uint32_t>(std::strlen(name) + 1u));
            if (!cstr) return false;
            for (std::size_t k = 0; k <= std::strlen(name); ++k)
                rt.memory().store8(cstr + static_cast<std::uint32_t>(k), static_cast<std::uint8_t>(name[k]));
            const std::uint32_t slot = sym_slots + static_cast<std::uint32_t>(i * 4u);
            guest_call(rt, G(0x00265b3cu), {slot, cstr}, nullptr, "symbol_from_cstr");
            mem_set32(rt, array + static_cast<std::uint32_t>(i * 4u), mem_u32(rt, slot));
            ++i;
        }
        mem_set32(rt, vec, array);
        mem_set32(rt, vec + 4u, array + static_cast<std::uint32_t>(n * 4u));
        mem_set32(rt, vec + 8u, array + static_cast<std::uint32_t>(n * 4u));
        return true;
    };
    std::uint32_t vec = 0, syms = 0;
    if (!make_symvec({"main", "pdistd", "main::pdistd"}, vec, syms)) return;
    const std::uint32_t module_slot = sc.alloc(4u);
    const std::uint32_t body_slot = sc.alloc(4u);
    const std::uint32_t nil_slot = sc.alloc(4u);
    guest_call(rt, G(0x00259438u), {module_slot}, nullptr, "module nil"); // holder_init_nil_259438
    guest_call(rt, G(0x00272ab4u), {body_slot, kGtHolderNullSlot}, nullptr, "body null copy");
    guest_call(rt, G(0x00272aa0u), {nil_slot}, nullptr, "nil empty");
    guest_call(rt, G(0x0027bd4cu), {scope, module_slot, vec}, nullptr, "module_object_define");
    const std::uint32_t module = mem_u32(rt, module_slot);
    debug_log("moddefine module=" + hex32(module) + " str='" + debug_object_string(rt, module) + "'");
    if (module) {
        const std::uint32_t vtbl = mem_u32(rt, module);
        const std::uint32_t fn = vtbl ? mem_u32(rt, vtbl + 0x1cu) : 0u;
        if (fn) {
            guest_call(rt, fn, {module, body_slot, nil_slot}, nullptr, "module value_1c");
        }
        const std::uint32_t body = mem_u32(rt, body_slot);
        debug_log("moddefine body=" + hex32(body) + " str='" + debug_object_string(rt, body) + "'");
        // REQUIRE pdistd on body scope, then lookup GetArgs
        const std::uint32_t cstr = sc.alloc(32u);
        const char* pn = "pdistd";
        for (std::size_t i = 0; i <= std::strlen(pn); ++i) rt.memory().store8(cstr + static_cast<std::uint32_t>(i), static_cast<std::uint8_t>(pn[i]));
        const std::uint32_t tmp = sc.alloc(16u);
        const std::uint32_t str_slot = sc.alloc(4u);
        guest_call(rt, G(0x00381eb8u), {str_slot, cstr, tmp}, nullptr, "string_from_cstr");
        const std::uint32_t status = guest_call_u32(rt, G(0x002780f8u), {body, str_slot}, "hmodule_find_qualified");
        debug_log("moddefine require status=" + hex32(status));
        debug_scope_lookup(rt, body, "GetArgs");
        debug_scope_lookup(rt, body, "MSound");
        debug_scope_lookup(rt, scope, "pdistd");
        // Probe the native static wrapper layout by calling +0x14 directly.
        debug_scope_lookup(rt, body, "GetArgs"); // keep temp accessible only via stdout
        log_guest_native_probe(rt, body, "GetArgs");
        log_guest_native_probe(rt, body, "MSound");
    }
}

void log_guest_native_probe(psprecomp::Runtime& rt, std::uint32_t scope, const char* name) {
    GuestScratch sc(rt);
    const std::uint32_t cstr = sc.alloc(128u);
    const std::uint32_t sym_slot = sc.alloc(4u);
    const std::uint32_t sym_array = sc.alloc(4u);
    const std::uint32_t vec = sc.alloc(12u);
    const std::uint32_t out2 = sc.alloc(4u);
    const std::uint32_t temp = sc.alloc(4u);
    if (!cstr || !sym_slot || !sym_array || !vec || !out2 || !temp) return;
    const std::size_t n = std::strlen(name);
    for (std::size_t i = 0; i < n; ++i) rt.memory().store8(cstr + static_cast<std::uint32_t>(i), static_cast<std::uint8_t>(name[i]));
    rt.memory().store8(cstr + static_cast<std::uint32_t>(n), 0u);
    guest_call(rt, G(0x00265b3cu), {sym_slot, cstr}, nullptr, "symbol_from_cstr");
    const std::uint32_t sym = mem_u32(rt, sym_slot);
    mem_set32(rt, sym_array, sym);
    mem_set32(rt, vec, sym_array);
    mem_set32(rt, vec + 4u, sym_array + 4u);
    mem_set32(rt, vec + 8u, sym_array + 4u);
    mem_set32(rt, out2, 0u);
    mem_set32(rt, temp, 0u);
    guest_call(rt, G(0x00273148u), {scope, out2, vec}, nullptr, "gt_find_method");
    guest_call(rt, G(0x00279a34u), {out2, scope, temp, vec}, nullptr, "gt_hmodule_find_member");
    const std::uint32_t obj = mem_u32(rt, temp);
    debug_log(std::string("native_obj ") + name + " obj=" + hex32(obj));
    if (!obj) { guest_call(rt, G(0x00265d68u), {sym_slot}, nullptr, "symbol_release"); return; }
    const std::uint32_t vtbl = mem_u32(rt, obj);
    const std::uint32_t fn14 = mem_u32(rt, obj + 0x14u);
    const std::uint32_t call_d0 = mem_u32(rt, vtbl + 0xd0u);
    debug_log("  vtbl=" + hex32(vtbl) + " fn14=" + hex32(fn14) + " d0=" + hex32(call_d0));
    if (fn14 != 0) {
        const std::uint32_t res_slot = sc.alloc(4u);
        const std::uint32_t argv_slot = sc.alloc(16u);
        mem_set32(rt, res_slot, 0u);
        const std::uint32_t args[4] = {res_slot, 0u, 0u, argv_slot};
        std::uint32_t v0 = 0;
        const bool ok = guest_call_raw(rt, fn14, args, 4, &v0, "native_probe_fn");
        const std::uint32_t res = mem_u32(rt, res_slot);
        debug_log(std::string("  fn14 call ok=") + (ok ? "1" : "0") +
                  " v0=" + hex32(v0) + " res=" + hex32(res) +
                  " str='" + (res ? debug_object_string(rt, res) : "") + "'");
    }
    guest_call(rt, G(0x00265d68u), {sym_slot}, nullptr, "symbol_release");
}

void debug_scope_lookup(psprecomp::Runtime& rt, std::uint32_t scope, const char* name) {
    GuestScratch scratch(rt);
    const std::uint32_t cstr = scratch.alloc(128u);
    const std::uint32_t sym_slot = scratch.alloc(4u);
    const std::uint32_t sym_array = scratch.alloc(4u);
    const std::uint32_t vec = scratch.alloc(12u);
    const std::uint32_t out1 = scratch.alloc(4u);
    const std::uint32_t out2 = scratch.alloc(4u);
    const std::uint32_t temp = scratch.alloc(4u);
    if (!cstr || !sym_slot || !sym_array || !vec || !out1 || !out2 || !temp) return;
    const std::size_t n = std::strlen(name);
    for (std::size_t i = 0; i < n; ++i) rt.memory().store8(cstr + static_cast<std::uint32_t>(i), static_cast<std::uint8_t>(name[i]));
    rt.memory().store8(cstr + static_cast<std::uint32_t>(n), 0u);
    guest_call(rt, G(0x00265b3cu), {sym_slot, cstr}, nullptr, "symbol_from_cstr");
    const std::uint32_t sym = mem_u32(rt, sym_slot);
    mem_set32(rt, sym_array, sym);
    mem_set32(rt, vec, sym_array);
    mem_set32(rt, vec + 4u, sym_array + 4u);
    mem_set32(rt, vec + 8u, sym_array + 4u);
    mem_set32(rt, out1, 0u);
    mem_set32(rt, out2, 0u);
    mem_set32(rt, temp, 0u);
    guest_call(rt, G(0x00273148u), {scope, out1, vec}, nullptr, "gt_find_method");
    guest_call(rt, G(0x00279a34u), {out2, scope, temp, vec}, nullptr, "gt_hmodule_find_member");
    const std::uint32_t tv = mem_u32(rt, temp);
    debug_log(std::string("lookup ") + name + " sym=" + hex32(sym) +
              " find_method=" + hex32(mem_u32(rt, out1)) +
              " hmodule_out=" + hex32(mem_u32(rt, out2)) +
              " hmodule_temp=" + hex32(tv) +
              (tv ? " vtable=" + hex32(mem_u32(rt, tv)) + " str='" + debug_object_string(rt, tv) + "'" : ""));
    guest_call(rt, G(0x00265d68u), {sym_slot}, nullptr, "symbol_release");
}

static int dispatch_entry(const char* entry_id, psprecomp::Runtime* rt,
                          psprecomp::AllegrexContext* ctx) {
    if (!entry_id || !rt || !ctx) return 0;
    GuestState& gs = guest_state();
    if (gs.rt != rt) {
        gs = GuestState{};
        gs.rt = rt;
    }
    if (ctx->gpr[28] != 0) gs.gp = ctx->gpr[28];
    if (!ensure_guest_arenas(*rt, gs.gp)) {
        rt->stop(std::string("adhoc_vm gtts guest arena allocation failed: ") + entry_id);
        ctx->pc = ctx->gpr[31];
        return 1;
    }
    const std::string id(entry_id);
    debug_log("entry " + id + " ra=" + hex32(ctx->gpr[31]));
    // In readable mode we do not claim the entry yet; GttsDiff1 owns the readable
    // runtime path.  gtts is our backend.
    if (id == "load_file") { handle_load_file(*rt, *ctx); return 1; }
    if (id == "load_string") { handle_load_string(*rt, *ctx); return 1; }
    if (id == "thread_ctor") { handle_thread_ctor(*rt, *ctx); return 1; }
    if (id == "thread_new") { handle_thread_new(*rt, *ctx); return 1; }
    if (id == "group_runner") { handle_unsupported(*rt, *ctx, entry_id); return 1; }
    if (id == "thread_run") { handle_thread_run(*rt, *ctx); return 1; }
    if (id == "vm_step") { handle_unsupported(*rt, *ctx, entry_id); return 1; }
    if (id == "call_code") { handle_call_code(*rt, *ctx); return 1; }
    if (id == "error_notify") { ctx->pc = ctx->gpr[31]; return 1; }
    return 0;
}

