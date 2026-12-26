// Recompiled Adhoc VM oracle for direct fixture runs.
//
// Runs in the already-initialised gt_headless runtime (heap/sysmem/threadman/HLE
// and EBOOT global constructors ready, ELF loaded/relocated, game module_start
// NOT run). All Adhoc VM execution goes through recompiled EBOOT guest functions
// at their fixed guest addresses; no host rewrite adapter is linked into the
// oracle path. The VM state is built fresh from the fixture (module bytes, entry
// code, thread, value stack, argv) and never reads game boot state.
//
// Emits the plain runner summary JSON consumed by tools/gtts/diff/engines/common.mjs
// (which wraps it into gtts-trace-v1).

#include "adhoc/recompiled_oracle.hpp"

#include <psprecomp/allegrex_context.hpp>
#include <psprecomp/runtime.hpp>

#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace gt::adhoc {
namespace {

constexpr std::uint32_t kGuestBase = 0x08804000u;  // PSP user load base for EBOOT
constexpr std::uint32_t kEbootLoadBase = 0x08804000u;
constexpr std::uint32_t kReturnTrap = 0x00000008u;

// EBOOT guest entry points (ELF address + kGuestBase).
constexpr std::uint32_t g_gt_alloc = kGuestBase + 0x00257c20u;           // gt_alloc(size, align)
constexpr std::uint32_t g_gt_value_new_int = kGuestBase + 0x00281b1cu;
constexpr std::uint32_t g_gt_value_new_bool = kGuestBase + 0x00293a6cu;
constexpr std::uint32_t g_gt_value_new_ulong = kGuestBase + 0x00259ee8u;
constexpr std::uint32_t g_ad_hoc_load_string = kGuestBase + 0x00298998u;
constexpr std::uint32_t g_ad_hoc_thread_new = kGuestBase + 0x0025eab8u;
constexpr std::uint32_t g_ad_hoc_call_code = kGuestBase + 0x0025edc8u;
constexpr std::uint32_t g_ad_hoc_thread_run = kGuestBase + 0x0025ff1cu;

// EBOOT data/vtable guest addresses (ELF data symbol address + kGuestBase).
constexpr std::uint32_t g_vt_int = kGuestBase + 0x004b4578u;
constexpr std::uint32_t g_vt_bool = kGuestBase + 0x004b8c00u;
constexpr std::uint32_t g_vt_float = kGuestBase + 0x004b7f20u;
constexpr std::uint32_t g_vt_long = kGuestBase + 0x004b4688u;
constexpr std::uint32_t g_vt_symbol_string = kGuestBase + 0x004b2b88u;
constexpr std::uint32_t g_vt_string = kGuestBase + 0x004b3328u;
constexpr std::uint32_t g_vt_void = kGuestBase + 0x004cf150u;
constexpr std::uint32_t g_gt_assert_fail = kGuestBase + 0x00257b7cu;

// ---------------------------------------------------------------------------
// Minimal JSON parser for gtts-fixture-v1
// ---------------------------------------------------------------------------
struct Json {
    enum class Type { Null, Bool, Number, String, Array, Object };
    Type type = Type::Null;
    bool b = false;
    double num = 0.0;
    std::string s;
    std::vector<Json> arr;
    std::map<std::string, Json> obj;

    const Json* get(const std::string& k) const {
        if (type != Type::Object) return nullptr;
        auto it = obj.find(k);
        return it == obj.end() ? nullptr : &it->second;
    }
    std::string str_or(const std::string& k, const std::string& def = "") const {
        const Json* v = get(k);
        return v && v->type == Type::String ? v->s : def;
    }
};

struct JsonParser {
    const std::string& text;
    std::size_t pos = 0;
    std::string err;

    explicit JsonParser(const std::string& t) : text(t) {}

    void skip_ws() {
        while (pos < text.size() && (std::isspace(static_cast<unsigned char>(text[pos])))) ++pos;
    }
    bool consume(char c) {
        skip_ws();
        if (pos < text.size() && text[pos] == c) { ++pos; return true; }
        return false;
    }
    bool parse_string(std::string& out) {
        skip_ws();
        if (pos >= text.size() || text[pos] != '"') { err = "expected string"; return false; }
        ++pos;
        out.clear();
        while (pos < text.size()) {
            char c = text[pos++];
            if (c == '"') return true;
            if (c == '\\') {
                if (pos >= text.size()) { err = "bad escape"; return false; }
                char e = text[pos++];
                switch (e) {
                    case '"': out.push_back('"'); break;
                    case '\\': out.push_back('\\'); break;
                    case '/': out.push_back('/'); break;
                    case 'b': out.push_back('\b'); break;
                    case 'f': out.push_back('\f'); break;
                    case 'n': out.push_back('\n'); break;
                    case 'r': out.push_back('\r'); break;
                    case 't': out.push_back('\t'); break;
                    case 'u': {
                        if (pos + 4 > text.size()) { err = "bad unicode escape"; return false; }
                        unsigned v = 0;
                        for (int i = 0; i < 4; ++i) {
                            char h = text[pos++];
                            v <<= 4;
                            if (h >= '0' && h <= '9') v |= static_cast<unsigned>(h - '0');
                            else if (h >= 'a' && h <= 'f') v |= static_cast<unsigned>(h - 'a' + 10);
                            else if (h >= 'A' && h <= 'F') v |= static_cast<unsigned>(h - 'A' + 10);
                            else { err = "bad unicode escape"; return false; }
                        }
                        if (v < 0x80) out.push_back(static_cast<char>(v));
                        else if (v < 0x800) {
                            out.push_back(static_cast<char>(0xc0 | (v >> 6)));
                            out.push_back(static_cast<char>(0x80 | (v & 0x3f)));
                        } else {
                            out.push_back(static_cast<char>(0xe0 | (v >> 12)));
                            out.push_back(static_cast<char>(0x80 | ((v >> 6) & 0x3f)));
                            out.push_back(static_cast<char>(0x80 | (v & 0x3f)));
                        }
                        break;
                    }
                    default: err = "bad escape"; return false;
                }
            } else {
                out.push_back(c);
            }
        }
        err = "unterminated string";
        return false;
    }
    bool parse_value(Json& out, int depth = 0) {
        if (depth > 64) { err = "too deep"; return false; }
        skip_ws();
        if (pos >= text.size()) { err = "unexpected end"; return false; }
        char c = text[pos];
        if (c == 'n') {
            if (text.compare(pos, 4, "null") != 0) { err = "bad null"; return false; }
            pos += 4; out.type = Json::Type::Null; return true;
        }
        if (c == 't' || c == 'f') {
            if (text.compare(pos, 4, "true") == 0) { pos += 4; out.type = Json::Type::Bool; out.b = true; return true; }
            if (text.compare(pos, 5, "false") == 0) { pos += 5; out.type = Json::Type::Bool; out.b = false; return true; }
            err = "bad literal"; return false;
        }
        if (c == '"') {
            out.type = Json::Type::String;
            return parse_string(out.s);
        }
        if (c == '[') {
            ++pos;
            out.type = Json::Type::Array;
            out.arr.clear();
            skip_ws();
            if (pos < text.size() && text[pos] == ']') { ++pos; return true; }
            for (;;) {
                Json elem;
                if (!parse_value(elem, depth + 1)) return false;
                out.arr.push_back(std::move(elem));
                skip_ws();
                if (pos < text.size() && text[pos] == ',') { ++pos; continue; }
                if (pos < text.size() && text[pos] == ']') { ++pos; return true; }
                err = "expected , or ]"; return false;
            }
        }
        if (c == '{') {
            ++pos;
            out.type = Json::Type::Object;
            out.obj.clear();
            skip_ws();
            if (pos < text.size() && text[pos] == '}') { ++pos; return true; }
            for (;;) {
                std::string key;
                if (!parse_string(key)) return false;
                if (!consume(':')) { err = "expected :"; return false; }
                Json val;
                if (!parse_value(val, depth + 1)) return false;
                out.obj.emplace(std::move(key), std::move(val));
                skip_ws();
                if (pos < text.size() && text[pos] == ',') { ++pos; continue; }
                if (pos < text.size() && text[pos] == '}') { ++pos; return true; }
                err = "expected , or }"; return false;
            }
        }
        if (c == '-' || (c >= '0' && c <= '9')) {
            const std::size_t start = pos;
            if (c == '-') ++pos;
            while (pos < text.size() && std::isdigit(static_cast<unsigned char>(text[pos]))) ++pos;
            if (pos < text.size() && text[pos] == '.') {
                ++pos;
                while (pos < text.size() && std::isdigit(static_cast<unsigned char>(text[pos]))) ++pos;
            }
            if (pos < text.size() && (text[pos] == 'e' || text[pos] == 'E')) {
                ++pos;
                if (pos < text.size() && (text[pos] == '+' || text[pos] == '-')) ++pos;
                while (pos < text.size() && std::isdigit(static_cast<unsigned char>(text[pos]))) ++pos;
            }
            out.type = Json::Type::Number;
            out.num = std::strtod(text.c_str() + start, nullptr);
            return true;
        }
        err = std::string("unexpected char ") + c;
        return false;
    }
};

bool parse_json_file(const std::string& path, Json& out, std::string& err) {
    std::ifstream in(path, std::ios::binary);
    if (!in) { err = "cannot open fixture: " + path; return false; }
    std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    JsonParser p(text);
    if (!p.parse_value(out)) { err = "fixture JSON: " + p.err; return false; }
    return true;
}

std::string json_escape(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (char c : s) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (static_cast<unsigned char>(c) < 0x20) {
                    char b[8];
                    std::snprintf(b, sizeof(b), "\\u%04x", static_cast<unsigned>(static_cast<unsigned char>(c)));
                    out += b;
                } else {
                    out.push_back(c);
                }
        }
    }
    return out;
}

// ---------------------------------------------------------------------------
// Guest memory / call helpers
// ---------------------------------------------------------------------------
struct GuestMem {
    psprecomp::Runtime& rt;
    explicit GuestMem(psprecomp::Runtime& r) : rt(r) {}
    std::uint32_t u32(std::uint32_t a) const { return rt.memory().load32(a); }
    void set32(std::uint32_t a, std::uint32_t v) { rt.memory().store32(a, v); }
    std::uint8_t u8(std::uint32_t a) const { return rt.memory().load8(a); }
    std::string cstr(std::uint32_t a, std::size_t max_len = 256) const {
        if (!a || !rt.memory().contains(a, 1)) return {};
        return rt.memory().read_c_string(a, max_len);
    }
};

std::string guest_cow_string(GuestMem& mem, std::uint32_t text, std::size_t max_len = 4096) {
    if (!text || !mem.rt.memory().contains(text, 1)) return {};
    std::size_t len = 0;
    if (mem.rt.memory().contains(text - 0xCu, 4)) len = mem.u32(text - 0xCu);
    if (len == 0 || len > max_len || !mem.rt.memory().contains(text, len)) return mem.cstr(text, max_len);
    std::string out;
    out.reserve(len);
    for (std::size_t i = 0; i < len; ++i) out.push_back(static_cast<char>(mem.u8(text + static_cast<std::uint32_t>(i))));
    return out;
}

std::string symbol_text(GuestMem& mem, std::uint32_t sym) {
    if (!sym) return {};
    std::uint32_t text = mem.u32(sym + 4);
    if (!text) return {};
    return guest_cow_string(mem, text);
}

struct OracleState {
    psprecomp::Runtime& rt;
    GuestMem mem;
    psprecomp::AllegrexContext base{};
    std::uint32_t gp = 0;
    std::uint32_t stack_base = 0;
    std::uint32_t stack_top = 0;
    std::string last_assert;
    std::uint32_t last_chained_target = 0;
    std::uint32_t last_fault_pc = 0;
    std::uint32_t last_fn = 0;

    OracleState(psprecomp::Runtime& r, const psprecomp::AllegrexContext& ctx)
        : rt(r), mem(r), base(ctx) {
        gp = base.gpr[28];
        if (gp == 0) gp = kGuestBase + 0x004e5390u;  // module gp fallback (0x08ce9390)
    }

    bool alloc_stack_and_scratch() {
        stack_base = gt::core::user_mem_alloc(0x20000u, true, 16u, 16u);
        if (stack_base == 0) stack_base = gt::core::user_mem_alloc(0x20000u, false, 16u, 16u);
        if (stack_base == 0) return false;
        stack_top = (stack_base + 0x20000u - 0x200u) & ~0xfu;
        rt.memory().zero(stack_base, 0x20000u);
        return true;
    }

    bool call(std::uint32_t fn, const std::vector<std::uint32_t>& args,
              std::uint32_t* out_v0, std::string& err) {
        psprecomp::AllegrexContext c = base;
        c.gpr.fill(0);
        c.gpr[26] = base.gpr[26];
        c.gpr[27] = base.gpr[27];
        c.gpr[28] = gp;
        c.gpr[29] = stack_top;
        c.gpr[30] = stack_top;
        c.gpr[31] = kReturnTrap;
        // Allegrex EABI passes the first 8 integer arguments in r4..r11
        // (a0-a3, t0-t3); only arguments 9+ live on the caller stack.
        for (std::size_t i = 0; i < args.size() && i < 8; ++i) c.gpr[4 + i] = args[i];
        for (std::size_t i = 8; i < args.size(); ++i) {
            const std::uint32_t slot = stack_top + 16u + static_cast<std::uint32_t>((i - 8) * 4u);
            if (!rt.memory().contains(slot, 4)) { err = "guest stack args overflow"; return false; }
            mem.set32(slot, args[i]);
        }
        c.pc = fn;
        last_fn = fn;
        if (std::getenv("GT_ADHOC_ORACLE_DEBUG"))
            std::fprintf(stderr, "[oracle-debug] call fn=0x%08x a0=0x%08x a1=0x%08x a2=0x%08x a3=0x%08x a4=0x%08x sp=0x%08x\n",
                         fn, c.gpr[4], c.gpr[5], c.gpr[6], c.gpr[7], c.gpr[8], c.gpr[29]);
        std::uint32_t steps = 0;
        try {
            while (c.pc != kReturnTrap && c.pc != 0u) {
                if (++steps > 8000000u) { err = "guest call step limit"; return false; }
                if (rt.stopped()) { err = "runtime stopped: " + rt.stop_reason(); return false; }
                if (!rt.has_function(c.pc)) {
                    err = "guest pc has no recompiled function: " + std::to_string(c.pc);
                    return false;
                }
                last_chained_target = c.pc;
                if (!rt.invoke_isolated_aot(c.pc, c)) {
                    err = "invoke_isolated_aot failed at 0x" + to_hex(c.pc);
                    return false;
                }
                if (rt.stopped()) { err = "runtime stopped: " + rt.stop_reason(); return false; }
            }
        } catch (const std::exception& ex) {
            err = ex.what();
            last_fault_pc = c.pc;
            if (std::getenv("GT_ADHOC_ORACLE_DEBUG"))
                std::fprintf(stderr, "[oracle-debug] fault fn=0x%08x pc=0x%08x last_target=0x%08x sp=0x%08x a0=0x%08x a1=0x%08x a2=0x%08x a3=0x%08x: %s\n",
                             fn, c.pc, last_chained_target, c.gpr[29], c.gpr[4], c.gpr[5], c.gpr[6], c.gpr[7], ex.what());
            return false;
        }
        if (out_v0) *out_v0 = c.gpr[2];
        return c.pc == kReturnTrap;
    }

    static std::string to_hex(std::uint32_t v) {
        char b[16];
        std::snprintf(b, sizeof(b), "%08x", v);
        return b;
    }
};

std::string guest_vtable_desc(std::uint32_t vt);
std::string value_json(GuestMem& mem, std::uint32_t obj, int depth = 0);

std::string value_json(GuestMem& mem, std::uint32_t obj, int depth) {
    if (depth > 16) return "{\"t\":\"ref\",\"id\":\"o1\"}";
    if (obj == 0) return "{\"t\":\"nil\"}";
    std::uint32_t vt = mem.u32(obj);
    if (vt == g_vt_int) {
        char b[64];
        std::snprintf(b, sizeof(b), "{\"t\":\"num\",\"kind\":\"int\",\"bits\":\"0x%08x\"}", mem.u32(obj + 0x14));
        return b;
    }
    if (vt == g_vt_bool) {
        std::string b = mem.u8(obj + 0x14) ? "true" : "false";
        return "{\"t\":\"bool\",\"v\":" + b + "}";
    }
    if (vt == g_vt_float) {
        char b[64];
        std::snprintf(b, sizeof(b), "{\"t\":\"num\",\"kind\":\"float\",\"bits\":\"0x%08x\"}", mem.u32(obj + 0x14));
        return b;
    }
    if (vt == g_vt_long) {
        char b[96];
        std::snprintf(b, sizeof(b), "{\"t\":\"num\",\"kind\":\"long\",\"bits\":\"0x%08x%08x\"}",
                      mem.u32(obj + 0x1c), mem.u32(obj + 0x18));
        return b;
    }
    if (vt == g_vt_string) {
        std::string text = guest_cow_string(mem, mem.u32(obj + 0x14));
        return "{\"t\":\"string\",\"v\":\"" + json_escape(text) + "\"}";
    }
    if (vt == g_vt_symbol_string) {
        std::uint32_t sym = mem.u32(obj + 0x14);
        std::string text = symbol_text(mem, sym);
        return "{\"t\":\"string\",\"v\":\"" + json_escape(text) + "\"}";
    }
    if (vt == g_vt_void) {
        return "{\"t\":\"void\"}";
    }
    // Non-primitive values are canonical object refs in the summary trace (same
    // policy as the readable adapter; full graph tracing is a later trace level).
    return "{\"t\":\"ref\",\"id\":\"o1\"}";
}

std::string guest_vtable_desc(std::uint32_t vt) {
    if (vt == g_vt_int) return "int";
    if (vt == g_vt_bool) return "bool";
    if (vt == g_vt_float) return "float";
    if (vt == g_vt_long) return "long";
    if (vt == g_vt_string) return "string";
    if (vt == g_vt_symbol_string) return "symbol";
    if (vt == g_vt_void) return "void";
    return {};
}

// Convert fixture "args" into guest argv array. nil -> nullptr; int/bool/ulong
// values are constructed with EBOOT value constructors; unsupported kinds fail.
bool build_fixture_args(OracleState& st, const Json* args, std::uint32_t argv_cell,
                        std::uint32_t argc, std::string& err) {
    if (!args || args->type != Json::Type::Array) {
        if (args && args->type != Json::Type::Null) { err = "fixture args must be array"; return false; }
        return true;
    }
    if (args->arr.size() != argc) { err = "fixture argc mismatch"; return false; }
    for (std::size_t i = 0; i < args->arr.size(); ++i) {
        const Json& a = args->arr[i];
        std::uint32_t obj = 0;
        if (a.type != Json::Type::Object) { err = "fixture arg must be value object"; return false; }
        std::string t = a.str_or("t");
        if (t == "nil" || t == "void" || t == "undef") {
            obj = 0;
        } else if (t == "bool") {
            const Json* v = a.get("v");
            bool bv = v && v->type == Json::Type::Bool && v->b;
            std::uint32_t cell = argv_cell + 0x80u + static_cast<std::uint32_t>(i * 4);
            st.mem.set32(cell, 0);
            std::string cerr;
            if (!st.call(g_gt_value_new_bool, {cell, bv ? 1u : 0u}, nullptr, cerr)) { err = "bool arg: " + cerr; return false; }
            obj = st.mem.u32(cell);
        } else if (t == "num" && a.str_or("kind") == "int") {
            std::string bits = a.str_or("bits");
            std::uint32_t v = static_cast<std::uint32_t>(std::strtoull(bits.c_str(), nullptr, 16));
            std::uint32_t cell = argv_cell + 0x80u + static_cast<std::uint32_t>(i * 4);
            st.mem.set32(cell, 0);
            std::string cerr;
            if (!st.call(g_gt_value_new_int, {cell, v}, nullptr, cerr)) { err = "int arg: " + cerr; return false; }
            obj = st.mem.u32(cell);
        } else {
            err = "unsupported fixture arg type " + t;
            return false;
        }
        st.mem.set32(argv_cell + static_cast<std::uint32_t>(i * 4), obj);
    }
    return true;
}

bool find_entry_code(OracleState& st, std::uint32_t code, const std::string& name,
                     std::uint32_t* out, int depth = 0) {
    if (!code || depth > 32) return false;
    std::uint32_t inst = st.mem.u32(code + 0x30);
    if (!inst) return false;
    std::uint32_t begin = st.mem.u32(inst + 0x1c);
    std::uint32_t end = st.mem.u32(inst + 0x20);
    if (!begin || end <= begin) return false;
    const std::uint32_t count = (end - begin) / 4u;
    for (std::uint32_t i = 0; i < count; ++i) {
        const std::uint32_t ins = st.mem.u32(begin + i * 4u);
        if (!ins) continue;
        const std::uint32_t opcode_line = st.mem.u32(ins + 4);
        const std::uint32_t op = opcode_line & 0xffu;
        if (op == 0x0au || op == 0x14u) {
            const std::uint32_t sym = st.mem.u32(ins + 8);
            const std::uint32_t child = st.mem.u32(ins + 12);
            if (name.empty() || symbol_text(st.mem, sym) == name) {
                *out = child;
                return child != 0;
            }
            if (child && find_entry_code(st, child, name, out, depth + 1)) return true;
        }
    }
    return false;
}

struct FailingContext {
    std::uint32_t opcode = 0xffffffffu;
    int pc = -1;
    int line = -1;
};

FailingContext read_failing_context(OracleState& st, std::uint32_t thread) {
    FailingContext fc;
    if (!thread || !st.rt.memory().contains(thread, 0x5c)) return fc;
    fc.line = static_cast<int>(st.mem.u32(thread + 0x18));
    std::uint32_t code = st.mem.u32(thread + 0x34);
    std::uint32_t pc = st.mem.u32(thread + 0x38);
    if (!code || !pc) return fc;
    std::uint32_t inst = st.mem.u32(code + 0x30);
    if (!inst) return fc;
    std::uint32_t begin = st.mem.u32(inst + 0x1c);
    if (!begin || pc <= begin) return fc;
    fc.pc = static_cast<int>((pc - begin) / 4u) - 1;
    std::uint32_t failing = st.mem.u32(pc - 4);
    if (failing && st.rt.memory().contains(failing, 8)) {
        fc.opcode = st.mem.u32(failing + 4) & 0xffu;
    }
    return fc;
}

std::string operator_name(GuestMem& mem, std::uint32_t thread, const FailingContext& fc) {
    // Re-scan the failing instruction operand symbol for BAD_OPERATOR messages.
    std::uint32_t code = mem.u32(thread + 0x34);
    if (!code) return {};
    std::uint32_t inst = mem.u32(code + 0x30);
    if (!inst) return {};
    std::uint32_t begin = mem.u32(inst + 0x1c);
    if (!begin || fc.pc < 0) return {};
    std::uint32_t failing = mem.u32(begin + static_cast<std::uint32_t>(fc.pc) * 4u);
    if (!failing) return {};
    std::uint32_t sym = mem.u32(failing + 8);
    return symbol_text(mem, sym);
}

struct ErrorInfo {
    std::string code;
    std::string message;
    std::string errorClass;
    std::string assertName;
    int pc = -1;
    int line = -1;
    std::string frame;
    bool caught = false;
};

ErrorInfo classify_vm_error(OracleState& st, std::uint32_t thread, const std::string& ex_what) {
    ErrorInfo e;
    FailingContext fc = read_failing_context(st, thread);
    e.pc = fc.pc;
    e.line = fc.line;
    e.frame = "";
    e.caught = false;
    const std::string& msg = st.last_assert;
    // EBOOT 0x00257b7c (the release-build assert stub) is an empty return: the
    // handler continues and then faults on the null object/field. Canonical
    // outcome is the EBOOT assert name plus the resulting guest fault; do not
    // translate it into the host VMs' invented BAD_*/NULL_* error codes.
    if (!msg.empty()) {
        e.code = "EBOOT_ASSERT";
        e.message = msg;
        e.errorClass = "eboot_assert_fault";
        e.assertName = msg;
        return e;
    }
    e.code = "VM_ERROR";
    e.errorClass = "vm_error";
    e.message = "recompiled guest fault: " + ex_what;
    return e;
}

std::string error_json(const ErrorInfo& e) {
    char b[128];
    std::string out = "{\"code\":\"" + json_escape(e.code) + "\",\"message\":\"" +
                      json_escape(e.message) + "\"";
    if (!e.errorClass.empty()) out += ",\"errorClass\":\"" + json_escape(e.errorClass) + "\"";
    if (!e.assertName.empty()) out += ",\"assert\":\"" + json_escape(e.assertName) + "\"";
    if (e.pc >= 0) {
        std::snprintf(b, sizeof(b), ",\"pc\":%d", e.pc);
        out += b;
    }
    if (e.line >= 0) {
        std::snprintf(b, sizeof(b), ",\"line\":%d", e.line);
        out += b;
    }
    out += ",\"frame\":\"" + json_escape(e.frame) + "\",\"caught\":false}";
    return out;
}

bool write_summary(const std::string& trace_out, bool ok, const std::string& state,
                   const std::string& result_json, const ErrorInfo* err,
                   const std::string& module_path, const std::string& entry_name,
                   std::string& werr) {
    std::string json = "{\"ok\":";
    json += ok ? "true" : "false";
    json += ",\"adhoc_vm\":\"recompiled\",\"module\":\"" + json_escape(module_path) +
            "\",\"entry\":\"" + json_escape(entry_name) + "\",\"state\":\"" + state +
            "\",\"result\":";
    json += ok ? result_json : "null";
    json += ",\"nativeCalls\":[],\"error\":";
    json += err ? error_json(*err) : "null";
    json += "}\n";
    if (trace_out.empty()) {
        std::printf("%s", json.c_str());
        return true;
    }
    std::ofstream out(trace_out, std::ios::binary | std::ios::trunc);
    if (!out) { werr = "cannot write trace json: " + trace_out; return false; }
    out << json;
    return static_cast<bool>(out);
}

}  // namespace

int gt_adhoc_oracle_run(psprecomp::Runtime& rt,
                        psprecomp::AllegrexContext& ctx,
                        const std::string& fixture_path,
                        const std::string& module_path,
                        const std::string& entry_name,
                        const std::string& trace_out,
                        const std::string& patch_level) {
    if (!patch_level.empty() && patch_level != "0101") {
        std::fprintf(stderr, "[adhoc-oracle] FPU patch level must be 0101, got %s\n", patch_level.c_str());
        return 2;
    }
    Json fixture;
    std::string jerr;
    if (!parse_json_file(fixture_path, fixture, jerr)) {
        std::fprintf(stderr, "[adhoc-oracle] %s\n", jerr.c_str());
        return 1;
    }
    std::string mod_path = module_path;
    auto ends_with = [](const std::string& s, const std::string& suf) {
        return s.size() >= suf.size() && s.compare(s.size() - suf.size(), suf.size(), suf) == 0;
    };
    const std::string fixture_mod = fixture.str_or("module");
    if (mod_path.empty() || ends_with(mod_path, ".BIN") || ends_with(mod_path, ".bin") ||
        ends_with(mod_path, ".PRX") || ends_with(mod_path, ".prx")) {
        mod_path = fixture_mod;
    }
    const Json* entry_obj = fixture.get("entry");
    std::string entry = entry_name.empty() ? (entry_obj ? entry_obj->str_or("name") : "") : entry_name;
    if (mod_path.empty()) mod_path = "extracted/vol/projects/gt5m/cursor/cursor.adc";
    std::ifstream mf(mod_path, std::ios::binary);
    if (!mf && !module_path.empty()) {
        mf.open(module_path, std::ios::binary);
        if (mf) mod_path = module_path;
    }
    if (!mf) {
        std::fprintf(stderr, "[adhoc-oracle] cannot open module: %s\n", mod_path.c_str());
        return 1;
    }
    std::vector<std::uint8_t> module_bytes((std::istreambuf_iterator<char>(mf)),
                                            std::istreambuf_iterator<char>());

    OracleState st(rt, ctx);
    // Capture assert strings attempted by EBOOT handlers (gt_assert_fail itself
    // is an empty stub in the shipped build; the caller proceeds to fault on the
    // missing object, which we classify below).
    static OracleState* g_active_oracle = nullptr;
    g_active_oracle = &st;
    rt.set_raw_hook_prologue([](psprecomp::Runtime& r,
                                        psprecomp::AllegrexContext& c,
                                        std::uint32_t address) -> bool {
        if (std::getenv("GT_ADHOC_ORACLE_DEBUG") && address == (kGuestBase + 0x00276ab0u)) {
            std::fprintf(stderr, "[oracle-debug] enter 0x276ab0 a0=0x%08x a1=0x%08x ra=0x%08x\n",
                         c.gpr[4], c.gpr[5], c.gpr[31]);
        }
        if (std::getenv("GT_ADHOC_ORACLE_DEBUG") && address == g_ad_hoc_call_code) {
            std::fprintf(stderr, "[oracle-debug] adhoc_call_code a0=0x%08x a1=0x%08x a2=0x%08x a3=0x%08x a4=0x%08x\n",
                         c.gpr[4], c.gpr[5], c.gpr[6], c.gpr[7], c.gpr[8]);
        }
        if (std::getenv("GT_ADHOC_ORACLE_DEBUG") && address == (kGuestBase + 0x00257a78u)) {
            std::fprintf(stderr, "[oracle-debug] gt_holder_copy dst=0x%08x src=0x%08x ra=0x%08x\n",
                         c.gpr[4], c.gpr[5], c.gpr[31]);
        }
        // EBOOT 0x00257b7c is an empty release-build assert stub. Record its
        // message but let it execute normally so the caller's control flow is
        // unchanged (returning true from the prologue hook would skip the
        // function and leave the caller's pc unresolved).
        if (address == g_gt_assert_fail && g_active_oracle) {
            if (c.gpr[4] && r.memory().contains(c.gpr[4], 1))
                g_active_oracle->last_assert = r.memory().read_c_string(c.gpr[4], 128u);
            else
                g_active_oracle->last_assert.clear();
            if (std::getenv("GT_ADHOC_ORACLE_DEBUG"))
                std::fprintf(stderr, "[oracle-debug] assert '%s' ra=0x%08x sp=0x%08x\n",
                             g_active_oracle->last_assert.c_str(), c.gpr[31], c.gpr[29]);
        }
        return false;
    });
    psprecomp::set_runtime_pre_chained_call_hook(
        [](psprecomp::Runtime&, psprecomp::AllegrexContext&, std::uint32_t target_pc, std::uint32_t) {
            if (g_active_oracle) g_active_oracle->last_chained_target = target_pc;
        });

    ErrorInfo err_info;
    auto fail = [&](const std::string& code, const std::string& msg, int pc = -1, int line = -1) -> int {
        ErrorInfo e;
        e.code = code;
        e.message = msg;
        e.pc = pc;
        e.line = line;
        e.frame = "";
        e.caught = false;
        std::string werr;
        write_summary(trace_out, false, "error", "null", &e, mod_path, entry, werr);
        if (!werr.empty()) std::fprintf(stderr, "[adhoc-oracle] %s\n", werr.c_str());
        g_active_oracle = nullptr;
        return 1;
    };

    if (!st.alloc_stack_and_scratch()) return fail("STACK_ALLOC", "cannot allocate guest stack");

    // Allocate guest scratch: module bytes, source string rep, cells, argv.
    const std::uint32_t mod_size = static_cast<std::uint32_t>(module_bytes.size()) + 1u;
    const std::uint32_t mod_buf = gt::core::user_mem_alloc(mod_size + 64u, true, 16u, 16u);
    const std::uint32_t rep_buf = gt::core::user_mem_alloc(mod_size + 64u, true, 16u, 16u);
    const std::uint32_t cells = gt::core::user_mem_alloc(0x400u, true, 16u, 16u);
    if (!mod_buf || !rep_buf || !cells) return fail("MEMORY", "cannot allocate guest scratch");
    for (std::uint32_t i = 0; i < module_bytes.size(); ++i) rt.memory().store8(mod_buf + i, module_bytes[i]);
    rt.memory().store8(mod_buf + static_cast<std::uint32_t>(module_bytes.size()), 0);
    // Crafted COW string rep (length/capacity/refs=-1/chars at +12).
    st.mem.set32(rep_buf + 0u, static_cast<std::uint32_t>(module_bytes.size()));
    st.mem.set32(rep_buf + 4u, static_cast<std::uint32_t>(module_bytes.size()));
    st.mem.set32(rep_buf + 8u, 0xffffffffu);
    for (std::uint32_t i = 0; i < module_bytes.size(); ++i) rt.memory().store8(rep_buf + 12u + i, module_bytes[i]);
    rt.memory().store8(rep_buf + 12u + static_cast<std::uint32_t>(module_bytes.size()), 0);
    const std::uint32_t source_slot = cells + 0x00u;
    const std::uint32_t code_slot = cells + 0x04u;
    const std::uint32_t thread_slot = cells + 0x08u;
    const std::uint32_t result_slot = cells + 0x0cu;
    const std::uint32_t argv_cell = cells + 0x20u;
    st.mem.set32(source_slot, rep_buf + 12u);
    st.mem.set32(code_slot, 0);
    st.mem.set32(thread_slot, 0);
    st.mem.set32(result_slot, 0);
    for (std::uint32_t i = 0; i < 0x200u; i += 4) st.mem.set32(cells + 0x20u + i, 0);

    std::string cerr;
    std::uint32_t v0 = 0;
    if (!st.call(g_ad_hoc_thread_new, {thread_slot}, &v0, cerr)) {
        return fail("VM_ERROR", "adhoc_thread_new failed: " + cerr);
    }
    const std::uint32_t thread = st.mem.u32(thread_slot);
    if (!thread) return fail("VM_ERROR", "adhoc_thread_new returned null");

    // Optional real VM context: initialize the fresh Adhoc system/root module
    // (EBOOT 0x299d14 / 0x297cb0) and use the root module as the entry code's
    // defining scope. Direct-fixture runs otherwise call code whose scope was
    // never linked by the module root's FUNCTION_DEFINE handler.
    bool use_module_scope = true;
    if (const Json* setup = fixture.get("setup")) {
        if (const Json* ms = setup->get("moduleScope"); ms && ms->type == Json::Type::Bool)
            use_module_scope = ms->b;
    }
    if (const char* env = std::getenv("GT_ADHOC_ORACLE_MODULE_SCOPE"))
        if (env[0] == '0' || env[0] == '\0') use_module_scope = false;
    std::uint32_t root_module = 0;
    if (use_module_scope) {
        const std::uint32_t system_cell = cells + 0x10u;
        st.mem.set32(system_cell, 0);
        std::uint32_t sys = 0;
        bool sys_ok = st.call(kGuestBase + 0x00299d14u, {system_cell}, &v0, cerr);
        sys = st.mem.u32(system_cell);
        std::uint32_t slot_addr = 0;
        if (sys_ok && sys) {
            bool slot_ok = st.call(kGuestBase + 0x00297cb0u, {sys}, &slot_addr, cerr);
            if (slot_ok && slot_addr && rt.memory().contains(slot_addr, 4u))
                root_module = st.mem.u32(slot_addr);
        }
        if (std::getenv("GT_ADHOC_ORACLE_DEBUG"))
            std::fprintf(stderr, "[oracle-debug] system_ok=%d sys=0x%08x slot=0x%08x root_module=0x%08x err=%s\n",
                         (int)sys_ok, sys, slot_addr, root_module, cerr.c_str());
    }

    // Load module through the recompiled EBOOT memory-stream loader.
    st.last_assert.clear();
    bool load_ok = st.call(g_ad_hoc_load_string, {0u, code_slot, source_slot}, &v0, cerr);
    const std::uint32_t root_code = st.mem.u32(code_slot);
    if (!root_code) {
        std::string detail = cerr.empty() ? ("v0=" + OracleState::to_hex(v0)) : cerr;
        if (!load_ok) return fail("LOAD_FAILED", "adhoc_load_string failed: " + detail, -1, -1);
        return fail("LOAD_FAILED", "adhoc_load_string returned null code", -1, -1);
    }

    std::uint32_t selected = 0;
    if (entry.empty()) {
        // Empty entry selects the module root frame (module init); readable and
        // gtts use the same convention.
        selected = root_code;
    } else if (!find_entry_code(st, root_code, entry, &selected) || !selected) {
        return fail("ENTRY_NOT_FOUND", entry);
    }
    if (root_module && selected) st.mem.set32(selected + 0x14u, root_module);

    const Json* args = fixture.get("args");
    std::uint32_t argc = 0;
    if (args && args->type == Json::Type::Array) argc = static_cast<std::uint32_t>(args->arr.size());
    if (!build_fixture_args(st, args, argv_cell, argc, cerr)) {
        return fail("FIXTURE_ERROR", cerr);
    }
    st.mem.set32(code_slot, selected);
    st.mem.set32(result_slot, 0);

    // Enter the selected function.
    st.last_assert.clear();
    bool enter_ok = st.call(g_ad_hoc_call_code, {thread, code_slot, result_slot, argc, argv_cell}, &v0, cerr);
    if (!enter_ok && !st.last_assert.empty()) {
        if (std::getenv("GT_ADHOC_ORACLE_DEBUG"))
            std::fprintf(stderr, "[oracle-debug] enter failed after assert '%s': err=%s fault_pc=0x%08x last_fn=0x%08x last_target=0x%08x\n",
                         st.last_assert.c_str(), cerr.c_str(), st.last_fault_pc, st.last_fn, st.last_chained_target);
        err_info = classify_vm_error(st, thread, cerr);
        std::string werr;
        write_summary(trace_out, false, "error", "null", &err_info, mod_path, entry, werr);
        g_active_oracle = nullptr;
        return 0;
    }
    if (!enter_ok) {
        if (std::getenv("GT_ADHOC_ORACLE_DEBUG"))
            std::fprintf(stderr, "[oracle-debug] load_ok=%d root=0x%08x selected=0x%08x thread=0x%08x argc=%u fault_pc=0x%08x\n",
                         (int)load_ok, root_code, selected, thread, argc, st.last_fault_pc);
        return fail("VM_ERROR", "adhoc_call_code failed: " + cerr);
    }

    std::uint32_t state = 0;
    bool run_failed = false;
    for (int iter = 0; iter < 128; ++iter) {
        st.last_assert.clear();
        std::string rerr;
        if (!st.call(g_ad_hoc_thread_run, {thread, 0u}, &state, rerr)) {
            run_failed = true;
            cerr = rerr;
            break;
        }
        if (state != 2u) break;
    }
    if (run_failed) {
        if (std::getenv("GT_ADHOC_ORACLE_DEBUG"))
            std::fprintf(stderr, "[oracle-debug] thread_run failed after assert '%s': err=%s fault_pc=0x%08x last_target=0x%08x state=%u\n",
                         st.last_assert.c_str(), cerr.c_str(), st.last_fault_pc, st.last_chained_target, state);
        err_info = classify_vm_error(st, thread, cerr);
        std::string werr;
        write_summary(trace_out, false, "error", "null", &err_info, mod_path, entry, werr);
        if (!werr.empty()) std::fprintf(stderr, "[adhoc-oracle] %s\n", werr.c_str());
        g_active_oracle = nullptr;
        return 0;
    }

    // Read result per readable adapter parity: state 1 uses stack top, otherwise
    // thread->result.
    std::uint32_t result_obj = st.mem.u32(thread + 0x4cu);
    if (state == 1u) {
        std::uint32_t stack = st.mem.u32(thread + 0x3cu);
        if (stack) {
            std::uint32_t top = st.mem.u32(stack + 0x1cu);
            std::uint32_t items = st.mem.u32(stack);
            if (top > 0 && items && rt.memory().contains(items + (top - 1) * 4u, 4u)) {
                result_obj = st.mem.u32(items + (top - 1) * 4u);
            }
        }
    }
    if (std::getenv("GT_ADHOC_ORACLE_DEBUG") && result_obj != 0) {
        std::fprintf(stderr, "[oracle-debug] result obj=0x%08x vtbl=0x%08x (int=0x%08x str=0x%08x bool=0x%08x float=0x%08x long=0x%08x void=0x%08x state=%u)\n",
                     result_obj, st.mem.u32(result_obj), g_vt_int, g_vt_symbol_string, g_vt_bool, g_vt_float, g_vt_long, g_vt_void, state);
    }
    std::string result_json = value_json(st.mem, result_obj);
    std::string state_name = (state == 0u || state == 1u) ? "done" : (state == 2u ? "yield" : "error");
    std::string werr;
    bool wrote = write_summary(trace_out, true, state_name, result_json, nullptr, mod_path, entry, werr);
    g_active_oracle = nullptr;
    if (!wrote) {
        std::fprintf(stderr, "[adhoc-oracle] %s\n", werr.c_str());
        return 1;
    }
    return 0;
}

}  // namespace gt::adhoc
