// Real-route Adhoc bytecode trace capture for gt_headless / gt_play.
//
// The recompiled Adhoc VM executes every bytecode handler through the guest
// function table.  A raw prologue hook on those handler entries records
// (thread, frame, instruction pc, opcode) with almost no perturbation; module
// loaders are observed to discover HCode/HInst frame metadata from the parsed
// in-memory module.  Output is streamed as gtts-route-trace-v1 JSON:
//   { schema, engine, events:[[thread,frame,pc,op],...],
//     modules:[...], frames:[...], hits:[[frame,pc],...], summary:{...} }
// frames carry only parsed guest metadata (module id, parent frame id, child
// slot + opcode, instruction count, source/name/line); tools/gtts/diff turns
// those into decompiler CFG frame keys and bytes->script mappings.
#include "adhoc/route_trace.hpp"

#include "psprecomp/runtime.hpp"
#include "psprecomp/allegrex_context.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace gt::adhoc {
namespace {

constexpr std::uint32_t kGuestBase = 0x08804000u;
constexpr std::uint32_t kLoadFileElf = 0x002987b8u;
constexpr std::uint32_t kLoadStringElf = 0x00298998u;
constexpr std::uint32_t kVmCallCodeElf = 0x0025edc8u;
constexpr std::uint32_t kVmThreadNewElf = 0x0025eab8u;

struct HandlerEntry {
    std::uint32_t elf;
    std::uint8_t op;
};

// Sorted by ELF address for binary search.
constexpr HandlerEntry kHandlers[] = {
    {0x41b758u, 17u}, // LOCAL_DEFINE
    {0x41b7a0u, 23u}, // NOP
    {0x41b7d8u, 27u}, // SET_STATE_OLD
    {0x41b808u, 31u}, // THROW
    {0x41b830u, 35u}, // UNDEF
    {0x41bb04u, 39u}, // SOURCE_FILE
    {0x41bb10u, 49u}, // LEAVE
    {0x41be90u, 62u}, // ELEMENT_EVAL
    {0x41bf70u, 53u}, // MAP_INSERT
    {0x41bfdcu, 47u}, // OBJECT_SELECTOR
    {0x41c060u, 44u}, // ASSIGN
    {0x41c0c8u, 37u}, // ATTRIBUTE_EVAL
    {0x41c16cu, 8u},  // EVAL
    {0x41c1acu, 1u},  // ASSIGN_OLD
    {0x41c224u, 4u},  // BINARY_ASSIGN_OPERATOR
    {0x41c318u, 5u},  // BINARY_OPERATOR
    {0x41c38cu, 22u}, // NIL_CONST
    {0x41c4ecu, 28u}, // STATIC_DEFINE
    {0x41c540u, 33u}, // UNARY_ASSIGN_OPERATOR
    {0x41c66cu, 34u}, // UNARY_OPERATOR
    {0x41c6dcu, 0u},  // ARRAY_CONST_OLD
    {0x41c7b0u, 12u}, // INT_CONST
    {0x41c7f4u, 29u}, // STRING_CONST
    {0x41c838u, 3u},  // ATTRIBUTE_PUSH
    {0x41c910u, 42u}, // MAP_CONST_OLD
    {0x41c9f0u, 6u},  // CALL
    {0x41ca90u, 9u},  // FLOAT_CONST
    {0x41cad0u, 25u}, // PRINT
    {0x41cb4cu, 38u}, // VARIABLE_EVAL
    {0x41cf54u, 43u}, // LONG_CONST
    {0x41cf98u, 46u}, // CALL_OLD
    {0x41d048u, 48u}, // SYMBOL_CONST
    {0x41d0dcu, 52u}, // MAP_CONST
    {0x41d118u, 56u}, // VOID_CONST
    {0x41d1d0u, 58u}, // UINT_CONST
    {0x41d214u, 59u}, // ULONG_CONST
    {0x41d258u, 60u}, // DOUBLE_CONST
    {0x41d29cu, 61u}, // ELEMENT_PUSH
    {0x41d2fcu, 65u}, // BOOL_CONST
    {0x41d4b4u, 64u}, // LOGICAL_OR
    {0x41d548u, 63u}, // LOGICAL_AND
    {0x41d5dcu, 19u}, // LOGICAL_OR_OLD
    {0x41d6a4u, 18u}, // LOGICAL_AND_OLD
    {0x41d76cu, 15u}, // JUMP_IF_FALSE
    {0x41d7f4u, 14u}, // JUMP_IF_TRUE
    {0x41d87cu, 13u}, // JUMP
    {0x41d8d0u, 11u}, // IMPORT
    {0x41dac0u, 50u}, // ARRAY_CONST
    {0x41db34u, 57u}, // ASSIGN_POP
    {0x41dba8u, 55u}, // SET_STATE
    {0x41dc08u, 54u}, // POP
    {0x41dc38u, 24u}, // POP_OLD
    {0x41dc84u, 2u},  // ATTRIBUTE_DEFINE
    {0x41dd48u, 16u}, // LIST_ASSIGN_OLD
    {0x41e1b0u, 45u}, // LIST_ASSIGN
    {0x41e5fcu, 51u}, // ARRAY_PUSH
    {0x41e7fcu, 26u}, // REQUIRE
    {0x41eb54u, 30u}, // STRING_PUSH
    {0x41f038u, 66u}, // MODULE_CONSTRUCTOR
    {0x41f080u, 21u}, // MODULE_DEFINE
    {0x41f158u, 7u},  // CLASS_DEFINE
    {0x41f3c0u, 32u}, // TRY_CATCH
    {0x41f3d0u, 10u}, // FUNCTION_DEFINE
    {0x41f660u, 20u}, // METHOD_DEFINE
    {0x41f8f0u, 40u}, // FUNCTION_CONST
    {0x41fb9cu, 41u}, // METHOD_CONST
    {0x41fe60u, 36u}, // VARIABLE_PUSH
};

struct ModuleRecord {
    std::uint32_t id = 0;
    std::string kind;   // "file" or "string"
    std::string path;   // load_file path when available
    std::string hash;   // fnv1a64 hex of load_string bytes when available
    std::uint64_t bytes = 0;
    std::uint32_t root_code = 0;
    bool walked = false;
};

struct FrameRecord {
    std::uint32_t id = 0;
    std::uint32_t module = 0;
    std::int32_t parent = -1;
    std::uint32_t slot = 0;
    std::uint32_t op = 0;
    std::uint32_t nins = 0;
    std::uint32_t hinst = 0;
    std::uint32_t line = 0;
    std::string source;
    std::string name;
};

struct PendingLoad {
    std::uint32_t out_slot = 0;
    std::uint32_t initial = 0;
    bool saw_zero = false;
    std::uint64_t age = 0;
    std::string kind;
    std::string path;
    std::string hash;
    std::uint64_t bytes = 0;
};

struct TraceState {
    bool configured = false;
    bool active = false;
    bool finished = false;
    psprecomp::Runtime* runtime = nullptr;
    std::string engine;
    std::string trace_path;
    std::FILE* file = nullptr;
    std::string outbuf;

    std::uint64_t event_count = 0;
    std::uint64_t hit_count = 0;
    std::uint64_t vblank_count = 0;
    std::uint32_t last_frame_index = 0;
    std::uint64_t raw_hooks = 0;

    std::vector<ModuleRecord> modules;
    std::vector<FrameRecord> frames;
    std::unordered_map<std::uint32_t, std::uint32_t> hinst_to_frame;
    std::unordered_map<std::uint32_t, std::uint32_t> thread_ids;
    std::vector<PendingLoad> pending;
    std::unordered_set<std::uint64_t> hits;
};

TraceState g_trace;

bool mem_ok(psprecomp::Runtime& rt, std::uint32_t address, std::uint32_t length) {
    if (address == 0u || length == 0u) return false;
    return rt.memory().contains(address, length);
}

bool read32(psprecomp::Runtime& rt, std::uint32_t address, std::uint32_t& out) {
    if (!mem_ok(rt, address, 4u)) return false;
    out = rt.memory().load32(address);
    return true;
}

bool read_cow_chars(psprecomp::Runtime& rt, std::uint32_t chars, std::string& out,
                    std::uint32_t max_len = 65536u) {
    out.clear();
    std::uint32_t len = 0;
    if (!chars || !mem_ok(rt, chars - 0x0Cu, 4u)) return false;
    len = rt.memory().load32(chars - 0x0Cu);
    if (len > max_len) return false;
    if (len != 0u && !mem_ok(rt, chars, len)) return false;
    out.resize(len);
    for (std::uint32_t i = 0; i < len; ++i) {
        out[i] = static_cast<char>(rt.memory().load8(chars + i));
    }
    while (!out.empty() && out.back() == '\0') out.pop_back();
    return true;
}

// Read a std::string slot (char** slot -> COW chars); tolerate direct chars.
bool read_slot_string(psprecomp::Runtime& rt, std::uint32_t slot, std::string& out) {
    out.clear();
    std::uint32_t chars = 0;
    if (read32(rt, slot, chars) && chars != 0u && read_cow_chars(rt, chars, out)) return true;
    if (read_cow_chars(rt, slot, out)) return true;
    return false;
}

std::uint64_t fnv1a64(psprecomp::Runtime& rt, std::uint32_t chars, std::uint32_t len) {
    std::uint64_t h = 14695981039346656037ull;
    for (std::uint32_t i = 0; i < len; ++i) {
        h ^= static_cast<std::uint64_t>(rt.memory().load8(chars + i));
        h *= 1099511628211ull;
    }
    return h;
}

void flush_outbuf() {
    if (!g_trace.file || g_trace.outbuf.empty()) return;
    std::fwrite(g_trace.outbuf.data(), 1u, g_trace.outbuf.size(), g_trace.file);
    g_trace.outbuf.clear();
}

void emit_raw(const char* data, std::size_t n) {
    g_trace.outbuf.append(data, n);
    if (g_trace.outbuf.size() >= (1u << 20)) flush_outbuf();
}

void emit_str(const char* s) { emit_raw(s, std::strlen(s)); }

std::string json_escape(const std::string& in) {
    std::string out;
    out.reserve(in.size() + 8u);
    for (unsigned char c : in) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (c < 0x20u) {
                    char buf[8];
                    std::snprintf(buf, sizeof(buf), "\\u%04x", static_cast<unsigned>(c));
                    out += buf;
                } else {
                    out.push_back(static_cast<char>(c));
                }
                break;
        }
    }
    return out;
}

bool handler_op(std::uint32_t pc, std::uint8_t& op) {
    if (pc < kGuestBase) return false;
    const std::uint32_t elf = pc - kGuestBase;
    std::size_t lo = 0, hi = sizeof(kHandlers) / sizeof(kHandlers[0]);
    while (lo < hi) {
        const std::size_t mid = lo + (hi - lo) / 2u;
        const std::uint32_t mid_elf = kHandlers[mid].elf;
        if (mid_elf == elf) {
            op = kHandlers[mid].op;
            return true;
        }
        if (mid_elf < elf) lo = mid + 1u;
        else hi = mid;
    }
    return false;
}

void walk_frame(psprecomp::Runtime& rt, ModuleRecord& module, std::uint32_t hcode,
                std::int32_t parent, std::uint32_t slot, std::uint32_t op, std::uint32_t depth) {
    if (depth > 64u || hcode == 0u || !mem_ok(rt, hcode, 0x34u)) return;
    std::uint32_t hinst = 0;
    if (!read32(rt, hcode + 0x30u, hinst) || hinst == 0u || !mem_ok(rt, hinst, 0x3Cu)) return;

    std::uint32_t frame_id = 0u;
    auto existing = g_trace.hinst_to_frame.find(hinst);
    if (existing == g_trace.hinst_to_frame.end()) {
        std::uint32_t begin = 0u, end = 0u;
        if (!read32(rt, hinst + 0x1Cu, begin) || !read32(rt, hinst + 0x20u, end)) return;
        if (begin == 0u || end < begin || !mem_ok(rt, begin, 4u)) return;
        const std::uint32_t nins = (end - begin) / 4u;
        if (nins > 200000u) return;

        FrameRecord f;
        f.id = static_cast<std::uint32_t>(g_trace.frames.size());
        f.module = module.id;
        f.parent = parent;
        f.slot = slot;
        f.op = op;
        f.nins = nins;
        f.hinst = hinst;
        read32(rt, hinst + 0x30u, f.line);
        std::uint32_t source_ptr = 0u, name_ptr = 0u;
        if (read32(rt, hinst + 0x28u, source_ptr)) read_cow_chars(rt, source_ptr, f.source, 4096u);
        if (read32(rt, hinst + 0x2Cu, name_ptr)) read_cow_chars(rt, name_ptr, f.name, 4096u);
        frame_id = f.id;
        g_trace.hinst_to_frame.emplace(hinst, frame_id);
        g_trace.frames.push_back(std::move(f));
    } else {
        frame_id = existing->second;
    }

    std::uint32_t begin = 0u, end = 0u;
    if (!read32(rt, hinst + 0x1Cu, begin) || !read32(rt, hinst + 0x20u, end)) return;
    if (begin == 0u || end < begin) return;
    const std::uint32_t nins = (end - begin) / 4u;
    for (std::uint32_t i = 0; i < nins; ++i) {
        std::uint32_t instr = 0u;
        if (!read32(rt, begin + i * 4u, instr) || !mem_ok(rt, instr, 8u)) continue;
        std::uint32_t opcode_line = 0u;
        if (!read32(rt, instr + 4u, opcode_line)) continue;
        const std::uint32_t child_op = opcode_line & 0xFFu;
        std::uint32_t child_code = 0u;
        if (child_op == 0x0au || child_op == 0x14u) {
            read32(rt, instr + 0x0Cu, child_code);
        } else if (child_op == 0x28u || child_op == 0x29u) {
            read32(rt, instr + 0x08u, child_code);
        }
        if (child_code != 0u && mem_ok(rt, child_code, 0x34u)) {
            walk_frame(rt, module, child_code, static_cast<std::int32_t>(frame_id), i, child_op, depth + 1u);
        }
    }
}

void walk_module(psprecomp::Runtime& rt, ModuleRecord& module) {
    if (module.root_code == 0u || !mem_ok(rt, module.root_code, 0x34u)) return;
    walk_frame(rt, module, module.root_code, -1, 0u, 0u, 0u);
    module.walked = true;
}

void walk_all_modules(psprecomp::Runtime& rt, bool only_unwalked) {
    for (auto& module : g_trace.modules) {
        if (only_unwalked && module.walked) continue;
        walk_module(rt, module);
    }
}

bool ensure_frame(psprecomp::Runtime& rt, std::uint32_t hinst, std::uint32_t& out_frame) {
    auto it = g_trace.hinst_to_frame.find(hinst);
    if (it != g_trace.hinst_to_frame.end()) {
        out_frame = it->second;
        return true;
    }
    walk_all_modules(rt, true);
    it = g_trace.hinst_to_frame.find(hinst);
    if (it != g_trace.hinst_to_frame.end()) {
        out_frame = it->second;
        return true;
    }
    // A module may still have gained frames while its parse completed; rescan all.
    walk_all_modules(rt, false);
    it = g_trace.hinst_to_frame.find(hinst);
    if (it != g_trace.hinst_to_frame.end()) {
        out_frame = it->second;
        return true;
    }
    return false;
}

void resolve_pending(psprecomp::Runtime& rt) {
    for (auto it = g_trace.pending.begin(); it != g_trace.pending.end();) {
        PendingLoad& p = *it;
        std::uint32_t current = 0u;
        if (!read32(rt, p.out_slot, current)) {
            ++it;
            continue;
        }
        if (current == 0u) p.saw_zero = true;
        if (current != 0u && (current != p.initial || p.saw_zero) && mem_ok(rt, current, 0x34u)) {
            ModuleRecord module;
            module.id = static_cast<std::uint32_t>(g_trace.modules.size());
            module.kind = p.kind;
            module.path = p.path;
            module.hash = p.hash;
            module.bytes = p.bytes;
            module.root_code = current;
            g_trace.modules.push_back(std::move(module));
            it = g_trace.pending.erase(it);
            continue;
        }
        ++it;
    }
}

void record_load_file(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    const std::uint32_t out_slot = ctx.gpr[4];
    if (!mem_ok(rt, out_slot, 4u)) return;
    PendingLoad p;
    p.out_slot = out_slot;
    read32(rt, out_slot, p.initial);
    p.kind = "file";
    read_slot_string(rt, ctx.gpr[6], p.path);
    g_trace.pending.push_back(std::move(p));
}

void record_load_string(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
    const std::uint32_t out_slot = ctx.gpr[5];
    if (!mem_ok(rt, out_slot, 4u)) return;
    PendingLoad p;
    p.out_slot = out_slot;
    read32(rt, out_slot, p.initial);
    p.kind = "string";
    std::uint32_t chars = 0u;
    std::uint32_t len = 0u;
    if (read32(rt, ctx.gpr[6], chars) && chars != 0u && mem_ok(rt, chars - 0x0Cu, 4u)) {
        len = rt.memory().load32(chars - 0x0Cu);
        if (len <= (32u << 20) && mem_ok(rt, chars, len)) {
            p.bytes = len;
            char buf[24];
            std::snprintf(buf, sizeof(buf), "%016llx",
                          static_cast<unsigned long long>(fnv1a64(rt, chars, len)));
            p.hash = buf;
        }
    }
    g_trace.pending.push_back(std::move(p));
}

std::uint32_t thread_id_for(std::uint32_t thread_ptr) {
    auto it = g_trace.thread_ids.find(thread_ptr);
    if (it != g_trace.thread_ids.end()) return it->second;
    const std::uint32_t id = static_cast<std::uint32_t>(g_trace.thread_ids.size() + 1u);
    g_trace.thread_ids.emplace(thread_ptr, id);
    return id;
}

void record_hit_event(std::uint32_t tid, std::uint32_t frame_id, std::uint32_t pc,
                      std::uint32_t op) {
    if (!g_trace.active || g_trace.finished) return;
    const std::uint64_t hit_key = (static_cast<std::uint64_t>(frame_id) << 32) | pc;
    if (g_trace.hits.insert(hit_key).second) ++g_trace.hit_count;
    if (g_trace.event_count != 0u) emit_raw(",", 1u);
    char line[96];
    const int n = std::snprintf(line, sizeof(line), "[%u,%u,%u,%u]", tid, frame_id, pc, op);
    if (n > 0) emit_raw(line, static_cast<std::size_t>(n));
    ++g_trace.event_count;
}

void record_opcode(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx, std::uint8_t h_op) {
    const std::uint32_t instr = ctx.gpr[4];
    const std::uint32_t thread = ctx.gpr[5];
    if (!mem_ok(rt, instr, 8u) || !mem_ok(rt, thread, 0x5Cu)) return;

    std::uint32_t opcode_line = 0u;
    read32(rt, instr + 4u, opcode_line);
    const std::uint8_t op = static_cast<std::uint8_t>(opcode_line & 0xFFu);
    (void)h_op;

    std::uint32_t code = 0u, hinst = 0u;
    if (!read32(rt, thread + 0x34u, code) || !mem_ok(rt, code, 0x34u)) return;
    if (!read32(rt, code + 0x30u, hinst) || hinst == 0u) return;
    std::uint32_t frame_id = 0u;
    if (!ensure_frame(rt, hinst, frame_id)) return;
    if (frame_id >= g_trace.frames.size()) return;
    const FrameRecord& frame = g_trace.frames[frame_id];

    std::uint32_t pc_after = 0u, begin = 0u;
    if (!read32(rt, thread + 0x38u, pc_after) || !read32(rt, frame.hinst + 0x1Cu, begin)) return;
    if (pc_after < begin + 4u) return;
    const std::uint32_t pc = (pc_after - 4u - begin) / 4u;
    if (pc >= frame.nins) return;

    const std::uint32_t tid = thread_id_for(thread);
    record_hit_event(tid, frame_id, pc, op);
}

bool route_raw_hook(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx,
                    std::uint32_t pc) noexcept {
    try {
        if (!g_trace.active || g_trace.finished) return false;
        ++g_trace.raw_hooks;
        if (!g_trace.pending.empty()) resolve_pending(rt);

        if (pc == kGuestBase + kLoadFileElf) {
            record_load_file(rt, ctx);
            return false;
        }
        if (pc == kGuestBase + kLoadStringElf) {
            record_load_string(rt, ctx);
            return false;
        }
        std::uint8_t op = 0u;
        if (!handler_op(pc, op)) return false;
        record_opcode(rt, ctx, op);
    } catch (...) {
        // Tracing must never disturb guest execution.
    }
    return false;
}

void write_prefix() {
    std::string prefix;
    prefix.reserve(128u);
    prefix += "{\"schema\":\"gtts-route-trace-v1\",\"engine\":\"";
    prefix += json_escape(g_trace.engine);
    prefix += "\",\"events\":[";
    emit_raw(prefix.data(), prefix.size());
}

void write_tail() {
    if (!g_trace.file || g_trace.finished) return;
    flush_outbuf();

    // Metadata arrays are written after the streamed event array.
    std::string tail;
    tail.reserve(4096u);
    tail += "],\"modules\":[";
    for (std::size_t i = 0; i < g_trace.modules.size(); ++i) {
        const ModuleRecord& m = g_trace.modules[i];
        if (i != 0u) tail += ",";
        tail += "{\"id\":" + std::to_string(m.id);
        tail += ",\"kind\":\"" + json_escape(m.kind) + "\"";
        tail += ",\"path\":\"" + json_escape(m.path) + "\"";
        tail += ",\"hash\":\"" + json_escape(m.hash) + "\"";
        tail += ",\"bytes\":" + std::to_string(m.bytes) + "}";
    }
    tail += "],\"frames\":[";
    for (std::size_t i = 0; i < g_trace.frames.size(); ++i) {
        const FrameRecord& f = g_trace.frames[i];
        if (i != 0u) tail += ",";
        tail += "{\"id\":" + std::to_string(f.id);
        tail += ",\"module\":" + std::to_string(f.module);
        tail += ",\"parent\":" + std::to_string(f.parent);
        tail += ",\"slot\":" + std::to_string(f.slot);
        tail += ",\"op\":" + std::to_string(f.op);
        tail += ",\"nins\":" + std::to_string(f.nins);
        tail += ",\"line\":" + std::to_string(f.line);
        tail += ",\"source\":\"" + json_escape(f.source) + "\"";
        tail += ",\"name\":\"" + json_escape(f.name) + "\"}";
    }
    tail += "],\"hits\":[";
    std::vector<std::uint64_t> hits(g_trace.hits.begin(), g_trace.hits.end());
    std::sort(hits.begin(), hits.end());
    for (std::size_t i = 0; i < hits.size(); ++i) {
        if (i != 0u) tail += ",";
        tail += "[" + std::to_string(hits[i] >> 32) + "," + std::to_string(hits[i] & 0xFFFFFFFFu) + "]";
    }
    tail += "],\"summary\":{\"events\":" + std::to_string(g_trace.event_count);
    tail += ",\"hits\":" + std::to_string(g_trace.hit_count);
    tail += ",\"modules\":" + std::to_string(g_trace.modules.size());
    tail += ",\"frames\":" + std::to_string(g_trace.frames.size());
    tail += ",\"threads\":" + std::to_string(g_trace.thread_ids.size());
    tail += ",\"vblanks\":" + std::to_string(g_trace.vblank_count);
    tail += ",\"finishFrame\":" + std::to_string(g_trace.last_frame_index);
    tail += ",\"pendingLoads\":" + std::to_string(g_trace.pending.size());
    tail += ",\"rawHooks\":" + std::to_string(g_trace.raw_hooks);
    tail += ",\"engine\":\"" + json_escape(g_trace.engine) + "\"}}\n";

    std::fwrite(tail.data(), 1u, tail.size(), g_trace.file);
    std::fflush(g_trace.file);
    std::fclose(g_trace.file);
    g_trace.file = nullptr;
    g_trace.finished = true;
    g_trace.active = false;
    if (g_trace.runtime != nullptr) {
        g_trace.runtime->set_raw_hook_prologue(nullptr);
        g_trace.runtime = nullptr;
    }
}

}  // namespace

int gt_adhoc_route_configure(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx,
                             const char* vm_name, const char* trace_json_path) {
    (void)ctx;
    if (g_trace.configured) return 0;
    g_trace.engine = vm_name ? vm_name : "unknown";
    g_trace.trace_path = trace_json_path ? trace_json_path : "";
    if (g_trace.trace_path.empty()) return 0;
    g_trace.file = std::fopen(g_trace.trace_path.c_str(), "wb");
    if (!g_trace.file) return -1;
    g_trace.configured = true;
    g_trace.active = true;
    g_trace.finished = false;
    g_trace.runtime = &rt;
    g_trace.event_count = 0;
    g_trace.hit_count = 0;
    g_trace.vblank_count = 0;
    g_trace.last_frame_index = 0;
    g_trace.raw_hooks = 0;
    g_trace.modules.clear();
    g_trace.frames.clear();
    g_trace.hinst_to_frame.clear();
    g_trace.thread_ids.clear();
    g_trace.pending.clear();
    g_trace.hits.clear();
    g_trace.outbuf.clear();
    write_prefix();
    // Only the recompiled VM executes generated handlers; gtts/readable runtime
    // dispatch is a separate backend and is reported by its own trace later.
    if (g_trace.engine == "recompiled") {
        rt.set_raw_hook_prologue(&route_raw_hook);
    }
    return 0;
}

void gt_adhoc_route_frame(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx,
                          std::uint32_t frame_index) {
    (void)rt;
    (void)ctx;
    if (!g_trace.active || g_trace.finished) return;
    ++g_trace.vblank_count;
    g_trace.last_frame_index = frame_index;
}

std::uint32_t gt_adhoc_route_vm_module(const char* kind, const char* path,
                                       const char* hash_hex,
                                       const unsigned char* bytes,
                                       std::size_t bytes_len) {
    constexpr std::uint32_t kInvalid = 0xFFFFFFFFu;
    if (!g_trace.active || g_trace.finished) return kInvalid;
    ModuleRecord m;
    m.id = static_cast<std::uint32_t>(g_trace.modules.size());
    m.kind = kind && *kind ? kind : "dispatch";
    m.path = path ? path : "";
    m.hash = hash_hex ? hash_hex : "";
    m.bytes = static_cast<std::uint64_t>(bytes_len);
    if (m.hash.empty() && bytes != nullptr && bytes_len != 0u) {
        std::uint64_t h = 14695981039346656037ull;
        for (std::size_t i = 0; i < bytes_len; ++i) {
            h ^= static_cast<std::uint64_t>(bytes[i]);
            h *= 1099511628211ull;
        }
        char buf[24];
        std::snprintf(buf, sizeof(buf), "%016llx", static_cast<unsigned long long>(h));
        m.hash = buf;
    }
    m.walked = true;
    g_trace.modules.push_back(std::move(m));
    return g_trace.modules.back().id;
}

std::uint32_t gt_adhoc_route_vm_frame(std::uint32_t module_id,
                                      std::int32_t parent_frame_id,
                                      std::uint32_t slot, std::uint32_t op,
                                      std::uint32_t nins, std::uint32_t line,
                                      const char* source, const char* name) {
    constexpr std::uint32_t kInvalid = 0xFFFFFFFFu;
    if (!g_trace.active || g_trace.finished) return kInvalid;
    if (module_id >= g_trace.modules.size()) return kInvalid;
    if (parent_frame_id < -1) return kInvalid;
    if (parent_frame_id >= 0 && static_cast<std::size_t>(parent_frame_id) >= g_trace.frames.size())
        return kInvalid;
    FrameRecord f;
    f.id = static_cast<std::uint32_t>(g_trace.frames.size());
    f.module = module_id;
    f.parent = parent_frame_id;
    f.slot = slot;
    f.op = op;
    f.nins = nins;
    f.line = line;
    f.source = source ? source : "";
    f.name = name ? name : "";
    g_trace.frames.push_back(std::move(f));
    return g_trace.frames.back().id;
}

void gt_adhoc_route_vm_opcode(std::uint32_t thread_id, std::uint32_t frame_id,
                              std::uint32_t pc, std::uint32_t op) {
    if (!g_trace.active || g_trace.finished) return;
    if (frame_id >= g_trace.frames.size()) return;
    if (pc >= g_trace.frames[frame_id].nins) return;
    record_hit_event(thread_id, frame_id, pc, op);
}

std::uint32_t gt_adhoc_route_guest_module(psprecomp::Runtime& rt,
                                          std::uint32_t root_code,
                                          const char* kind, const char* path,
                                          const char* hash_hex,
                                          const unsigned char* bytes,
                                          std::size_t bytes_len,
                                          std::uint32_t* out_root_frame_id) {
    constexpr std::uint32_t kInvalid = 0xFFFFFFFFu;
    if (out_root_frame_id) *out_root_frame_id = kInvalid;
    if (!g_trace.active || g_trace.finished) return kInvalid;
    if (root_code == 0u || !mem_ok(rt, root_code, 0x34u)) return kInvalid;
    ModuleRecord m;
    m.id = static_cast<std::uint32_t>(g_trace.modules.size());
    m.kind = kind && *kind ? kind : "file";
    m.path = path ? path : "";
    m.hash = hash_hex ? hash_hex : "";
    m.bytes = static_cast<std::uint64_t>(bytes_len);
    if (m.hash.empty() && bytes != nullptr && bytes_len != 0u) {
        std::uint64_t h = 14695981039346656037ull;
        for (std::size_t i = 0; i < bytes_len; ++i) {
            h ^= static_cast<std::uint64_t>(bytes[i]);
            h *= 1099511628211ull;
        }
        char buf[24];
        std::snprintf(buf, sizeof(buf), "%016llx", static_cast<unsigned long long>(h));
        m.hash = buf;
    }
    m.root_code = root_code;
    m.walked = false;
    g_trace.modules.push_back(std::move(m));
    const std::uint32_t module_id = g_trace.modules.back().id;
    walk_module(rt, g_trace.modules.back());
    std::uint32_t hinst = 0u;
    if (out_root_frame_id && read32(rt, root_code + 0x30u, hinst)) {
        auto it = g_trace.hinst_to_frame.find(hinst);
        if (it != g_trace.hinst_to_frame.end()) *out_root_frame_id = it->second;
    }
    return module_id;
}

std::uint32_t gt_adhoc_route_guest_frame_for_hinst(std::uint32_t hinst) {
    constexpr std::uint32_t kInvalid = 0xFFFFFFFFu;
    if (!g_trace.active || g_trace.finished) return kInvalid;
    auto it = g_trace.hinst_to_frame.find(hinst);
    return it == g_trace.hinst_to_frame.end() ? kInvalid : it->second;
}

void gt_adhoc_route_guest_opcode(std::uint32_t thread_id, std::uint32_t hinst,
                                 std::uint32_t pc, std::uint32_t op) {
    constexpr std::uint32_t kInvalid = 0xFFFFFFFFu;
    const std::uint32_t frame_id = gt_adhoc_route_guest_frame_for_hinst(hinst);
    if (frame_id == kInvalid) return;
    gt_adhoc_route_vm_opcode(thread_id, frame_id, pc, op);
}

void gt_adhoc_route_finish(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx,
                           std::uint32_t frame_index) {
    (void)rt;
    (void)ctx;
    if (!g_trace.configured || g_trace.finished) return;
    if (!g_trace.pending.empty()) resolve_pending(rt);
    g_trace.last_frame_index = frame_index;
    // Any remaining frames discovered after the last handler are walked before
    // writing metadata; this is cheap and never touches guest state.
    walk_all_modules(rt, true);
    write_tail();
}

}  // namespace gt::adhoc
