// G3 standalone Adhoc script runner: gt_adhoc_run <module.adc> [--vm gtts|readable]
// [--fn <entry>] [--fixture <fixture.json>] [--trace-json <out>] [--json].
// Recompiled VM is the in-game oracle only; --vm recompiled exits 2 here.
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <csignal>
#include <execinfo.h>
#include <unistd.h>
#include <deque>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

#include "adhoc/gtts_redirect.hpp"
#include "adhoc/gtts_native_policy.hpp"
#include "adhoc/gtts_bridge.hpp"
#include "mod/tables/json.hpp"

using gt::adhoc::AdhocVmMode;
using gt::mod::tables::Json;

namespace {

// ---- small SHA-256 (FIPS 180-4) for module hashing in traces ------------------
struct Sha256 {
    uint32_t h[8];
    uint64_t len = 0;
    uint8_t buf[64];
    size_t fill = 0;
    Sha256() {
        const uint32_t init[8] = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
        std::memcpy(h, init, sizeof(h));
    }
    static uint32_t rotr(uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }
    void block(const uint8_t* p) {
        static const uint32_t k[64] = {
            0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
            0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
            0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
            0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
            0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
            0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
            0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
            0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
        uint32_t w[64];
        for (int i = 0; i < 16; ++i)
            w[i] = (uint32_t(p[4*i]) << 24) | (uint32_t(p[4*i+1]) << 16) | (uint32_t(p[4*i+2]) << 8) | p[4*i+3];
        for (int i = 16; i < 64; ++i)
            w[i] = (rotr(w[i-2],17)^rotr(w[i-2],19)^(w[i-2]>>10)) + w[i-7] +
                   (rotr(w[i-15],7)^rotr(w[i-15],18)^(w[i-15]>>3)) + w[i-16];
        uint32_t a=h[0],b=h[1],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],hh=h[7];
        for (int i = 0; i < 64; ++i) {
            uint32_t t1 = hh + (rotr(e,6)^rotr(e,11)^rotr(e,25)) + ((e&f)^(~e&g)) + k[i] + w[i];
            uint32_t t2 = (rotr(a,2)^rotr(a,13)^rotr(a,22)) + ((a&b)^(a&c)^(b&c));
            hh=g; g=f; f=e; e=d+t1; d=c; c=b; b=a; a=t1+t2;
        }
        h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;h[5]+=f;h[6]+=g;h[7]+=hh;
    }
    void update(const uint8_t* p, size_t n) {
        len += n;
        while (n) {
            size_t take = 64 - fill;
            if (take > n) take = n;
            std::memcpy(buf + fill, p, take);
            fill += take; p += take; n -= take;
            if (fill == 64) { block(buf); fill = 0; }
        }
    }
    std::string hex() {
        uint64_t bits = len * 8;
        uint8_t pad = 0x80;
        update(&pad, 1);
        uint8_t zero = 0;
        while (fill != 56) update(&zero, 1);
        uint8_t lenbuf[8];
        for (int i = 0; i < 8; ++i) lenbuf[i] = uint8_t(bits >> (56 - 8*i));
        update(lenbuf, 8);
        static const char* hx = "0123456789abcdef";
        std::string out;
        out.reserve(64);
        for (int i = 0; i < 8; ++i)
            for (int j = 7; j >= 0; --j) out.push_back(hx[(h[i] >> (4*j)) & 0xf]);
        return out;
    }
};

std::string sha256_file(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    Sha256 s;
    char buf[16384];
    while (f) {
        f.read(buf, sizeof(buf));
        std::streamsize n = f.gcount();
        if (n > 0) s.update(reinterpret_cast<const uint8_t*>(buf), static_cast<size_t>(n));
    }
    return s.hex();
}

std::string json_escape(const std::string& s) {
    std::string out;
    for (unsigned char c : s) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (c < 0x20) {
                    char b[8]; std::snprintf(b, sizeof(b), "\\u%04x", c); out += b;
                } else out.push_back(static_cast<char>(c));
        }
    }
    return out;
}

std::string json_value_to_text(const Json& v) {
    if (v.type == Json::Type::Null) return "null";
    if (v.type == Json::Type::Bool) return v.boolean ? "true" : "false";
    if (v.type == Json::Type::String) return "\"" + json_escape(v.string) + "\"";
    if (v.type == Json::Type::Number) {
        char b[64];
        std::snprintf(b, sizeof(b), "%.17g", v.number);
        return b;
    }
    if (v.type == Json::Type::Array) {
        std::string s = "[";
        for (size_t i = 0; i < v.array.size(); ++i) {
            if (i) s += ",";
            s += json_value_to_text(v.array[i]);
        }
        return s + "]";
    }
    std::string s = "{";
    for (size_t i = 0; i < v.object.size(); ++i) {
        if (i) s += ",";
        s += "\"" + json_escape(v.object[i].first) + "\":" + json_value_to_text(v.object[i].second);
    }
    return s + "}";
}

// ---- trace value serialization ------------------------------------------------
std::string hex_bits(uint64_t bits, int width) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "0x%0*llx", width, static_cast<unsigned long long>(bits));
    return buf;
}

struct ValueEmitter {
    gtts_adhoc::GttsBridge* bridge = nullptr;
    std::string objects_json;      // fragments "o1":{...}
    int next_id = 1;
    bool has_objects = false;

    std::string emit(const gtts_adhoc::HValue& v) {
        using namespace gtts_adhoc;
        switch (v.tag) {
            case HV_NIL: return "{\"t\":\"nil\"}";
            case HV_VOID: return "{\"t\":\"void\"}";
            case HV_BOOL: return std::string("{\"t\":\"bool\",\"v\":") + (v.bits ? "true" : "false") + "}";
            case HV_INT: return std::string("{\"t\":\"num\",\"kind\":\"int\",\"bits\":\"") + hex_bits(v.bits & 0xffffffffull, 8) + "\"}";
            case HV_UINT: return std::string("{\"t\":\"num\",\"kind\":\"int\",\"bits\":\"") + hex_bits(v.bits & 0xffffffffull, 8) + "\"}";
            case HV_LONG: return std::string("{\"t\":\"num\",\"kind\":\"long\",\"bits\":\"") + hex_bits(v.bits, 16) + "\"}";
            case HV_ULONG: return std::string("{\"t\":\"num\",\"kind\":\"ulong\",\"bits\":\"") + hex_bits(v.bits, 16) + "\"}";
            case HV_FLOAT: return std::string("{\"t\":\"num\",\"kind\":\"float\",\"bits\":\"") + hex_bits(v.bits & 0xffffffffull, 8) + "\"}";
            case HV_DOUBLE: return std::string("{\"t\":\"num\",\"kind\":\"double\",\"bits\":\"") + hex_bits(v.bits, 16) + "\"}";
            case HV_STRING:
                return "{\"t\":\"string\",\"v\":\"" + json_escape(std::string(v.string_ptr ? v.string_ptr : "", v.string_len)) + "\"}";
            case HV_SYMBOL:
                return "{\"t\":\"symbol\",\"v\":\"" + json_escape(std::string(v.string_ptr ? v.string_ptr : "", v.string_len)) + "\"}";
            case HV_OBJECT:
            case HV_EXCEPTION: {
                if (v.object == nullptr) return "{\"t\":\"nil\"}";
                int id = next_id++;
                std::string oid = "o" + std::to_string(id);
                std::string node = "{\"type\":\"object\"";
                if (bridge != nullptr) {
                    uint32_t count = 0;
                    if (bridge->arena().array_count(v.object, &count) == 0) {
                        node = "{\"type\":\"array\",\"items\":[";
                        for (uint32_t i = 0; i < count; ++i) {
                            if (i) node += ",";
                            node += emit(bridge->arena().array_get(v.object, i));
                        }
                        node += "]";
                    }
                }
                node += "}";
                if (has_objects) objects_json += ",";
                has_objects = true;
                objects_json += "\"" + oid + "\":" + node;
                return "{\"t\":\"ref\",\"id\":\"" + oid + "\"}";
            }
            default:
                return "{\"t\":\"nil\"}";
        }
    }
};

// ---- fixture JSON parsing -----------------------------------------------------
bool parse_li_bits(const Json& j, uint64_t* out, int width) {
    if (!j.is_string()) return false;
    std::string s = j.string;
    if (s.size() < 3 || s[0] != '0' || (s[1] != 'x' && s[1] != 'X')) return false;
    uint64_t v = 0;
    for (size_t i = 2; i < s.size(); ++i) {
        char c = s[i];
        int d = (c >= '0' && c <= '9') ? c - '0' : (c >= 'a' && c <= 'f') ? c - 'a' + 10 :
                (c >= 'A' && c <= 'F') ? c - 'A' + 10 : -1;
        if (d < 0) return false;
        v = (v << 4) | uint64_t(d);
    }
    if (width < 64) v &= ((1ull << width) - 1);
    *out = v;
    return true;
}

bool json_to_hvalue(const Json& j, gtts_adhoc::GttsBridge& bridge, gtts_adhoc::HValue* out, std::string* error) {
    using namespace gtts_adhoc;
    if (!j.is_object()) { *error = "value must be an object"; return false; }
    const Json* t = j.get("t");
    if (!t || !t->is_string()) { *error = "value missing t"; return false; }
    const std::string& tag = t->string;
    HValue v{};
    if (tag == "nil" || tag == "undef") { v = bridge.make_nil(); }
    else if (tag == "void") { v.tag = HV_VOID; v.bits = 0; }
    else if (tag == "bool") {
        const Json* b = j.get("v");
        v = bridge.make_bool(b && b->is_bool() && b->boolean);
    } else if (tag == "num") {
        const Json* kind = j.get("kind");
        const Json* bits = j.get("bits");
        uint64_t raw = 0;
        if (!kind || !kind->is_string() || !bits || !parse_li_bits(*bits, &raw, 64)) {
            *error = "bad num value"; return false;
        }
        if (kind->string == "int") { v.tag = HV_INT; v.bits = raw & 0xffffffffull; }
        else if (kind->string == "long") { v.tag = HV_LONG; v.bits = raw; }
        else if (kind->string == "ulong") { v.tag = HV_ULONG; v.bits = raw; }
        else if (kind->string == "float") { v.tag = HV_FLOAT; v.bits = raw & 0xffffffffull; }
        else if (kind->string == "double") { v.tag = HV_DOUBLE; v.bits = raw; }
        else { *error = "bad num kind"; return false; }
    } else if (tag == "string" || tag == "symbol") {
        const Json* s = j.get("v");
        if (!s || !s->is_string()) { *error = "bad string value"; return false; }
        v = tag == "string" ? bridge.make_string(s->string) : bridge.make_symbol(s->string);
    } else {
        *error = "unsupported argument value tag: " + tag;
        return false;
    }
    *out = v;
    return true;
}

struct FixtureNatives {
    struct Entry { std::string name; uint32_t id; int arity; };
    std::vector<Entry> entries;
    std::vector<Json> args;
};

struct FixturePolicy {
    std::string mod_id;
    std::vector<std::string> permissions;
    bool unsafe = false;
    bool player_granted = false;
    std::vector<gtts_adhoc::ModNativeImport> imports;
};

void parse_profile_object(const Json& obj, FixturePolicy* policy) {
    if (!obj.is_object()) return;
    if (const Json* id = obj.get("id"); id && id->is_string()) policy->mod_id = id->string;
    if (const Json* id = obj.get("modId"); id && id->is_string()) policy->mod_id = id->string;
    if (const Json* ps = obj.get("permissions"); ps && ps->is_array()) {
        policy->permissions.clear();
        for (const auto& p : ps->array) if (p.is_string()) policy->permissions.push_back(p.string);
    }
    if (const Json* u = obj.get("unsafe"); u && u->is_bool()) policy->unsafe = u->boolean;
    if (const Json* pg = obj.get("playerGranted"); pg && pg->is_bool()) policy->player_granted = pg->boolean;
    if (const Json* pg = obj.get("player_granted"); pg && pg->is_bool()) policy->player_granted = pg->boolean;
    if (const Json* im = obj.get("imports"); im && im->is_array()) {
        for (const auto& item : im->array) {
            gtts_adhoc::ModNativeImport imp{};
            if (item.is_string()) {
                const std::string& text = item.string;
                const size_t sep = text.find("::");
                if (sep != std::string::npos) {
                    imp.module = text.substr(0, sep);
                    imp.name = text.substr(sep + 2);
                } else {
                    const size_t dot = text.rfind('.');
                    if (dot != std::string::npos && text.rfind("gtts:", 0) == 0) {
                        imp.module = text.substr(0, dot);
                        imp.name = text.substr(dot + 1);
                    } else {
                        imp.native_id = text;
                    }
                }
            } else if (item.is_object()) {
                if (const Json* m = item.get("module"); m && m->is_string()) imp.module = m->string;
                if (const Json* n = item.get("name"); n && n->is_string()) imp.name = n->string;
                if (const Json* ni = item.get("nativeId"); ni && ni->is_string()) imp.native_id = ni->string;
                if (const Json* ni = item.get("native_id"); ni && ni->is_string()) imp.native_id = ni->string;
                if (const Json* id = item.get("id"); id && id->is_string()) imp.native_id = id->string;
            }
            if (!imp.module.empty() || !imp.name.empty() || !imp.native_id.empty()) {
                policy->imports.push_back(std::move(imp));
            }
        }
    }
}

bool parse_fixture(const std::string& path, std::string* entry, std::vector<Json>* args,
                   FixtureNatives* natives, FixturePolicy* policy, std::string* error) {
    std::ifstream f(path, std::ios::binary);
    if (!f) { *error = "cannot open fixture: " + path; return false; }
    std::string text((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    Json root;
    std::string jerr;
    if (!gt::mod::tables::parse_json(text, &root, &jerr)) { *error = "fixture JSON: " + jerr; return false; }
    if (const Json* en = root.get("entry")) {
        if (const Json* nm = en->get("name"); nm && nm->is_string() && !nm->string.empty()) {
            if (entry->empty()) *entry = nm->string;
        }
    }
    if (const Json* a = root.get("args"); a && a->is_array()) {
        for (const auto& item : a->array) args->push_back(item);
    }
    if (const Json* ns = root.get("natives"); ns && ns->is_array()) {
        for (const auto& n : ns->array) {
            FixtureNatives::Entry e{};
            if (const Json* fn = n.get("fn"); fn && fn->is_string()) e.name = fn->string;
            if (const Json* id = n.get("id"); id && id->is_string()) {
                e.id = static_cast<uint32_t>(std::strtoul(id->string.c_str(), nullptr, 0));
            }
            if (const Json* ar = n.get("arity"); ar && ar->is_number()) e.arity = static_cast<int>(ar->number);
            if (!e.name.empty()) natives->entries.push_back(e);
        }
    }
    if (const Json* prof = root.get("profile"); prof && prof->is_object()) parse_profile_object(*prof, policy);
    else parse_profile_object(root, policy);
    return true;
}

template <typename BridgeT>
bool make_fixture_args(const std::vector<Json>& jargs, BridgeT& bridge,
                       std::vector<gtts_adhoc::HValue>* out, std::string* error) {
    for (const auto& item : jargs) {
        gtts_adhoc::HValue v{};
        if (!json_to_hvalue(item, bridge, &v, error)) return false;
        out->push_back(v);
    }
    return true;
}

struct NativeRecorder {
    struct Call {
        std::string id;
        std::string fn;
        int argc = 0;
        std::vector<gtts_adhoc::HValue> args;
        gtts_adhoc::HValue out{};
        bool has_out = false;
        bool error = false;
        std::string message;
    };
    gtts_adhoc::GttsBridge* bridge = nullptr;
    std::vector<Call> calls;
    std::deque<std::string> strings;
    std::vector<std::pair<uint32_t, std::string>> id_names;
    std::string name_for(uint32_t id) const {
        for (const auto& [i, n] : id_names) if (i == id) return n;
        return "native_" + std::to_string(id);
    }
    gtts_adhoc::HValue clone_value(const gtts_adhoc::HValue& in) {
        gtts_adhoc::HValue v = in;
        if ((v.tag == gtts_adhoc::HV_STRING || v.tag == gtts_adhoc::HV_SYMBOL ||
             v.tag == gtts_adhoc::HV_EXCEPTION || v.tag == gtts_adhoc::HV_VOID) &&
            v.string_ptr != nullptr) {
            strings.emplace_back(v.string_ptr, v.string_len);
            const std::string& stored = strings.back();
            v.string_ptr = stored.data();
            v.string_len = static_cast<uint32_t>(stored.size());
        }
        return v;
    }
    std::string id_string_for(uint32_t id) const {
        char b[32]; std::snprintf(b, sizeof(b), "0x%08x", id); return b;
    }
};

thread_local NativeRecorder* g_recorder = nullptr;

void record_native_wrapper(gtts_adhoc::HValue* out, gtts_adhoc::NativeContext* ctx, int argc,
                           gtts_adhoc::HObject** argv) {
    using namespace gtts_adhoc;
    NativeRecorder* rec = g_recorder;
    if (rec == nullptr) return;
    NativeRecorder::Call call;
    call.argc = argc;
    const uint32_t nid = ctx ? ctx->native_id : 0;
    call.id = rec->id_string_for(nid);
    call.fn = rec->name_for(nid);
    for (int i = 0; i < argc; ++i) {
        HValue v{};
        if (argv && argv[i]) v = argv[i]->value;
        call.args.push_back(rec->clone_value(v));
    }
    if (call.fn == "bridge_call") {
        if (ctx == nullptr || ctx->bridge == nullptr || argc != 4 || argv == nullptr ||
            argv[0] == nullptr || argv[1] == nullptr) {
            if (ctx) ctx->set_error("E_ARGS", "bridge_call expects 4 arguments");
        } else {
            HValue arg_value{};
            arg_value.tag = HV_INT;
            arg_value.bits = static_cast<uint32_t>(argv[2]->value.as_int());
            HValue method_result{};
            if (ctx->bridge->call_method(ctx->thread_id, argv[0], "twice", 1, &arg_value, &method_result) != 0) {
                ctx->set_error("E_REENTER", "script method call failed");
            } else {
                if (argv[1]->vtbl && argv[1]->vtbl->array_push) {
                    argv[1]->vtbl->array_push(argv[1], &method_result);
                }
                if (out) *out = method_result;
                call.out = rec->clone_value(method_result);
                call.has_out = true;
            }
        }
    } else if (call.fn == "TestNative") {
        if (argc >= 1 && argv && argv[0] && argv[0]->vtbl && argv[0]->vtbl->array_push) {
            HValue seven{}; seven.tag = HV_INT; seven.bits = 7;
            argv[0]->vtbl->array_push(argv[0], &seven);
        }
        HValue seven{}; seven.tag = HV_INT; seven.bits = 7;
        if (out) *out = seven;
        call.out = seven;
        call.has_out = true;
    } else if (call.fn == "TestNative2") {
        call.out = rec->bridge ? rec->bridge->make_nil() : HValue{};
        call.has_out = true;
        if (out) *out = call.out;
    } else if (call.fn == "bridge_error") {
        if (ctx) ctx->set_error("E_BRIDGE", "bridge native failure");
        call.out = rec->bridge ? rec->bridge->make_nil() : HValue{};
        call.has_out = true;
    } else if (gtts_adhoc::is_gtts_binding_name(call.fn)) {
        call.out = rec->bridge ? rec->bridge->make_nil() : HValue{};
        call.has_out = true;
        if (out) *out = call.out;
    } else {
        call.out = rec->bridge ? rec->bridge->make_nil() : HValue{};
        call.has_out = true;
        if (out) *out = call.out;
        if (ctx) ctx->set_error("NATIVE_UNIMPLEMENTED", ("standalone fixture double not defined for " + call.fn).c_str());
    }
    if (ctx && ctx->has_error()) {
        call.error = true;
        call.message = ctx->error_message;
    }
    rec->calls.push_back(std::move(call));
}

}  // namespace

int main(int argc, char** argv) {
    if (std::getenv("GT_ADHOC_BACKTRACE")) {
        static auto handler = [](int sig) {
            void* frames[32];
            int n = backtrace(frames, 32);
            std::fprintf(stderr, "SIG %d backtrace:\n", sig);
            backtrace_symbols_fd(frames, n, 2);
            _exit(128 + sig);
        };
        std::signal(SIGSEGV, handler);
        std::signal(SIGABRT, handler);
    }
    std::string module_path;
    AdhocVmMode mode = AdhocVmMode::Gtts;
    bool have_vm = false;
    bool json_out = false;
    std::string fn;
    std::string fixture_path;
    std::string trace_json_path;
    std::string hits_out_path;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--vm" && i + 1 < argc) {
            auto parsed = gt::adhoc::parse_adhoc_vm_mode(argv[++i]);
            if (!parsed) {
                std::cerr << "--vm must be gtts or readable (recompiled oracle is in gt_headless/gt_play)\n";
                return 2;
            }
            mode = *parsed;
            have_vm = true;
        } else if (a == "--fn" && i + 1 < argc) fn = argv[++i];
        else if (a == "--fixture" && i + 1 < argc) fixture_path = argv[++i];
        else if (a == "--trace-json" && i + 1 < argc) trace_json_path = argv[++i];
        else if (a == "--hits-out" && i + 1 < argc) hits_out_path = argv[++i];
        else if (a == "--json") json_out = true;
        else if (a == "--help" || a == "-h") {
            std::cout << "usage: gt_adhoc_run <module.adc> [--vm gtts|readable] [--fn <entry>] [--fixture <json>] [--trace-json <path>] [--json]\n";
            return 0;
        } else if (!module_path.empty()) {
            std::cerr << "unexpected argument: " << a << "\n";
            return 2;
        } else {
            module_path = a;
        }
    }
    (void)have_vm;
    if (module_path.empty()) {
        std::cerr << "usage: gt_adhoc_run <module.adc> [--vm gtts|readable] [--json]\n";
        return 2;
    }
    if (!gt::adhoc::mode_allowed_standalone(mode)) {
        std::cerr << gt::adhoc::mode_rejection_reason(mode, true) << "\n";
        return 2;
    }
    const std::string module_sha = sha256_file(module_path);

    // Parse fixture args/natives/entry using a throwaway bridge only for value creation;
    // the actual run bridge is created below.
    std::string fixture_entry;
    FixtureNatives fixture_natives;
    FixturePolicy fixture_policy;
    std::vector<Json> fixture_arg_json;
    std::string parse_error;
    if (!fixture_path.empty()) {
        if (!parse_fixture(fixture_path, &fixture_entry, &fixture_arg_json, &fixture_natives, &fixture_policy, &parse_error)) {
            std::cerr << parse_error << "\n";
            return 1;
        }
    }
    if (fn.empty() && !fixture_entry.empty()) fn = fixture_entry;

    // Build canonical trace completion fields. For fixtures args must be rebuilt on the
    // real bridge; for plain module runs args are empty.
    gtts_adhoc::BridgeConfig config{};
    config.backend = gtts_adhoc::GttsObjectBackend::Native64;
    config.trace_enabled = true;
    // Direct fixtures run shipped scripts whose HModule.load resolves module
    // paths against the extracted game volume (same root the runtime bridge uses).
    {
        std::error_code ec;
        const auto root = std::filesystem::absolute(std::filesystem::path("extracted/vol"), ec);
        if (!ec && std::filesystem::is_directory(root, ec)) {
            config.module_root = root.lexically_normal().string();
        }
    }

    auto emit_result_json = [&](bool ok, const std::string& engine, const std::string& result_json,
                                const std::string& native_json, const std::string& error_json,
                                const std::string& state_str) {
        std::string out = "{";
        out += "\"ok\":" + std::string(ok ? "true" : "false");
        out += ",\"adhoc_vm\":\"" + engine + "\"";
        out += ",\"module\":\"" + json_escape(module_path) + "\"";
        out += ",\"module_sha256\":\"" + module_sha + "\"";
        out += ",\"entry\":\"" + json_escape(fn) + "\"";
        out += ",\"state\":\"" + state_str + "\"";
        out += ",\"result\":" + result_json;
        out += ",\"nativeCalls\":[" + native_json + "]";
        out += ",\"error\":" + error_json;
        out += "}\n";
        if (json_out) std::cout << out;
        else std::cout << out;
        return 0;
    };

    if (mode == AdhocVmMode::Gtts) {
        gtts_adhoc::GttsBridge bridge(config);
        if (!bridge.valid()) {
            std::cerr << "failed to create gtts-vm\n";
            return 1;
        }
        NativeRecorder recorder;
        recorder.bridge = &bridge;
        g_recorder = &recorder;
        std::vector<gtts_adhoc::AllowedHostNative> host_natives;
        for (const auto& e : fixture_natives.entries) {
            if (gtts_adhoc::is_gtts_binding_name(e.name)) continue;  // gtts bindings are policy-controlled
            if (!bridge.register_native(e.name.c_str(), e.id, &record_native_wrapper)) {
                std::cerr << "failed to register fixture native " << e.name << "\n";
                g_recorder = nullptr;
                return 1;
            }
            recorder.id_names.emplace_back(e.id, e.name);
            host_natives.push_back(gtts_adhoc::AllowedHostNative{e.name, e.id});
        }
        // Register standard bridge fixture natives for direct fixture runs.
        bridge.register_native("bridge_call", 7, &record_native_wrapper);
        bridge.register_native("bridge_error", 8, &record_native_wrapper);
        bridge.register_native("echo_object", 20, &record_native_wrapper);
        recorder.id_names.emplace_back(7, "bridge_call");
        recorder.id_names.emplace_back(8, "bridge_error");
        recorder.id_names.emplace_back(20, "echo_object");
        host_natives.push_back({"bridge_call", 7});
        host_natives.push_back({"bridge_error", 8});
        host_natives.push_back({"echo_object", 20});
        gtts_adhoc::ModNativePolicy policy{};
        policy.grant.mod_id = fixture_policy.mod_id;
        policy.grant.permissions = fixture_policy.permissions;
        policy.grant.unsafe = fixture_policy.unsafe;
        policy.grant.player_granted = fixture_policy.player_granted;
        policy.imports = fixture_policy.imports;
        auto registered = gtts_adhoc::install_mod_native_policy(bridge, policy, &record_native_wrapper, host_natives);
        for (const auto& r : registered) recorder.id_names.emplace_back(r.id, r.name);
        const int32_t module = bridge.load_module_file(module_path.c_str());
        if (module < 0) {
            g_recorder = nullptr;
            ValueEmitter empty;
            std::string err = "{\"code\":\"" + json_escape(bridge.last_error_code()) +
                              "\",\"message\":\"" + json_escape(std::string(bridge.last_error().message)) +
                              "\",\"caught\":false}";
            return emit_result_json(false, "gtts", "null", "", err, "error");
        }
        std::vector<gtts_adhoc::HValue> run_args;
        if (!make_fixture_args(fixture_arg_json, bridge, &run_args, &parse_error)) {
            g_recorder = nullptr;
            std::cerr << parse_error << "\n";
            return 1;
        }
        uint32_t thread = 0;
        int32_t rc = 0;
        if (!fn.empty()) {
            if (!bridge.module_find_entry(module, fn.c_str())) {
                g_recorder = nullptr;
                std::string err = "{\"code\":\"ENTRY_NOT_FOUND\",\"message\":\"" + json_escape(fn) + "\",\"caught\":false}";
                return emit_result_json(false, "gtts", "null", "", err, "error");
            }
            rc = bridge.create_entry_thread(module, fn.c_str(), static_cast<uint32_t>(run_args.size()),
                                            run_args.empty() ? nullptr : run_args.data(), &thread);
        } else {
            rc = bridge.create_root_thread(module, static_cast<uint32_t>(run_args.size()),
                                           run_args.empty() ? nullptr : run_args.data(), &thread);
        }
        gtts_adhoc::HValue result{};
        int32_t state = -1;
        if (rc == 0) {
            for (int guard = 0; guard < 64; ++guard) {
                rc = bridge.run_thread(thread, &result, &state);
                if (rc != 0 || state != GTTS_THREAD_YIELDED) break;
                bridge.notify_boundary(thread);
                bridge.resume_thread(thread);
            }
        }
        if (!hits_out_path.empty()) {
            std::vector<int> pcs;
            for (const auto& rec : bridge.trace()) {
                if (rec.kind != 1) continue;
                const size_t at = rec.args.find("pc=");
                if (at == std::string::npos) continue;
                const int pc = std::atoi(rec.args.c_str() + at + 3);
                if (std::find(pcs.begin(), pcs.end(), pc) == pcs.end()) pcs.push_back(pc);
            }
            std::ofstream hf(hits_out_path, std::ios::binary);
            hf << "{\"pcs\":[";
            for (size_t i = 0; i < pcs.size(); ++i) { if (i) hf << ","; hf << pcs[i]; }
            hf << "]}\n";
        }
        g_recorder = nullptr;
        GttsError terr{};
        if (rc != 0) bridge.thread_error(thread, &terr);
        bool ok = rc == 0;
        ValueEmitter emitter;
        emitter.bridge = &bridge;
        std::string result_val = ok ? emitter.emit(result) : "null";
        std::string native_json;
        for (size_t i = 0; i < recorder.calls.size(); ++i) {
            const auto& c = recorder.calls[i];
            if (i) native_json += ",";
            ValueEmitter arg_em; arg_em.bridge = &bridge;
            std::string args = "[";
            for (size_t k = 0; k < c.args.size(); ++k) {
                if (k) args += ",";
                args += arg_em.emit(c.args[k]);
            }
            args += "]";
            std::string out_val = c.has_out ? arg_em.emit(c.out) : "null";
            native_json += "{\"id\":\"" + json_escape(c.id) + "\",\"fn\":\"" + json_escape(c.fn) +
                           "\",\"argc\":" + std::to_string(c.argc) + ",\"args\":" + args +
                           ",\"out\":" + out_val + ",\"ret\":" + out_val + ",\"mutated\":[]" +
                           ",\"framePointer\":false,\"nested\":false,\"error\":null}";
            if (arg_em.has_objects) {
                if (emitter.has_objects) emitter.objects_json += ",";
                emitter.objects_json += arg_em.objects_json;
                emitter.has_objects = true;
            }
        }
        std::string error_json = "null";
        if (!ok) {
            error_json = "{\"code\":\"" + json_escape(bridge.last_error_code()) +
                         "\",\"message\":\"" + json_escape(std::string(bridge.last_error().message)) +
                         "\",\"pc\":" + std::to_string(bridge.last_error().pc) +
                         ",\"line\":" + std::to_string(bridge.last_error().line) +
                         ",\"frame\":\"" + json_escape(std::string(bridge.last_error().frame)) +
                         "\",\"caught\":" + (bridge.last_error().caught ? "true" : "false") + "}";
        }
        if (!trace_json_path.empty()) {
            std::vector<gtts_adhoc::HValue> input_values;
            for (const auto& v : run_args) input_values.push_back(v);
            ValueEmitter input_em;
            input_em.bridge = &bridge;
            std::string input_args = "[";
            for (size_t i = 0; i < input_values.size(); ++i) {
                if (i) input_args += ",";
                input_args += input_em.emit(input_values[i]);
            }
            input_args += "]";
            std::string objects_json = emitter.objects_json;
            if (input_em.has_objects) {
                if (!objects_json.empty()) objects_json += ",";
                objects_json += input_em.objects_json;
            }
            std::string trace = "{";
            trace += "\"traceFormat\":\"gtts-trace-v1\"";
            trace += ",\"harnessVersion\":\"20261217-gtts-g4-r1\"";
            trace += ",\"engine\":\"gtts\",\"adhoc_vm\":\"gtts\"";
            trace += ",\"module\":{\"path\":\"" + json_escape(module_path) + "\",\"sha256\":\"" + module_sha + "\"}";
            trace += ",\"entry\":{\"frame\":null,\"name\":\"" + json_escape(fn.empty() ? "<root>" : fn) + "\"}";
            trace += ",\"inputs\":{\"args\":" + input_args + "}";
            trace += ",\"events\":[{\"seq\":0,\"kind\":\"boundary\",\"boundary\":\"completion\",";
            trace += "\"thread\":{\"id\":1,\"state\":\"" + std::string(ok ? "done" : "error") + "\",\"exception\":null},";
            trace += "\"frames\":[],\"roots\":{\"globals\":{\"t\":\"nil\"},\"stacks\":[]},";
            trace += "\"objects\":{" + objects_json + "},\"nativeCalls\":[" + native_json + "],";
            trace += "\"error\":" + error_json + "}]";
            trace += ",\"result\":{\"ok\":" + std::string(ok ? "true" : "false") + ",\"value\":" + result_val +
                     ",\"error\":" + error_json + "}}\n";
            std::ofstream tf(trace_json_path, std::ios::binary);
            tf << trace;
        }
        std::string state_str = ok ? (state == GTTS_THREAD_RETURNED || state == GTTS_THREAD_DONE ? "done" : "yield") : "error";
        int exit_code = emit_result_json(ok, "gtts", result_val, native_json, error_json, state_str);
        return ok ? exit_code : 1;
    }

    // readable C VM adapter. Convert fixture args into HValue storage with stable strings.
    std::deque<std::string> readable_strings;
    std::vector<gtts_adhoc::HValue> readable_args;
    {
        for (const auto& item : fixture_arg_json) {
            if (!item.is_object()) continue;
            const Json* t = item.get("t");
            if (!t || !t->is_string()) continue;
            gtts_adhoc::HValue v{};
            if (t->string == "nil" || t->string == "undef") { v.tag = gtts_adhoc::HV_NIL; }
            else if (t->string == "void") { v.tag = gtts_adhoc::HV_VOID; }
            else if (t->string == "bool") { v.tag = gtts_adhoc::HV_BOOL; const Json* b = item.get("v"); v.bits = (b && b->is_bool() && b->boolean) ? 1 : 0; }
            else if (t->string == "num") {
                const Json* kind = item.get("kind"); const Json* bits = item.get("bits");
                uint64_t raw = 0;
                if (!kind || !kind->is_string() || !bits || !parse_li_bits(*bits, &raw, 64)) continue;
                if (kind->string == "int") { v.tag = gtts_adhoc::HV_INT; v.bits = raw & 0xffffffffull; }
                else if (kind->string == "long") { v.tag = gtts_adhoc::HV_LONG; v.bits = raw; }
                else if (kind->string == "ulong") { v.tag = gtts_adhoc::HV_ULONG; v.bits = raw; }
                else if (kind->string == "float") { v.tag = gtts_adhoc::HV_FLOAT; v.bits = raw & 0xffffffffull; }
                else if (kind->string == "double") { v.tag = gtts_adhoc::HV_DOUBLE; v.bits = raw; }
            } else if (t->string == "string" || t->string == "symbol") {
                const Json* sv = item.get("v");
                if (!sv || !sv->is_string()) continue;
                readable_strings.push_back(sv->string);
                const std::string& stored = readable_strings.back();
                v.tag = t->string == "string" ? gtts_adhoc::HV_STRING : gtts_adhoc::HV_SYMBOL;
                v.string_ptr = stored.data();
                v.string_len = static_cast<uint32_t>(stored.size());
            } else continue;
            readable_args.push_back(v);
        }
    }
    gt::adhoc::ReadableRunRequest req{};
    req.module_path = module_path;
    req.entry = fn;
    req.argc = static_cast<int>(readable_args.size());
    req.argv_values = readable_args.empty() ? nullptr : readable_args.data();
    req.trace = !trace_json_path.empty();
    auto rr = gt::adhoc::run_readable_module(req);
    if (!rr.ok) {
        std::string err = "{\"code\":\"" + json_escape(rr.error_code) +
                          "\",\"message\":\"" + json_escape(rr.error_message) + "\"";
        if (rr.has_error_position) {
            err += ",\"pc\":" + std::to_string(rr.error_pc) +
                   ",\"line\":" + std::to_string(rr.error_line) +
                   ",\"frame\":\"" + json_escape(rr.error_frame) + "\"";
        }
        err += ",\"caught\":false}";
        return emit_result_json(false, "readable", "null", "", err, "error");
    }
    // rr.json is a runner result object from the readable adapter.
    Json parsed;
    std::string jerr;
    std::string result_val = "null";
    std::string native_json;
    std::string error_json = "null";
    bool ok = true;
    std::string state_str = "done";
    if (gt::mod::tables::parse_json(rr.json, &parsed, &jerr)) {
        if (const Json* o = parsed.get("ok"); o && o->is_bool()) ok = o->boolean;
        if (const Json* st = parsed.get("state"); st && st->is_string()) state_str = st->string;
        if (const Json* er = parsed.get("error"); er) {
            if (er->type == Json::Type::Null) error_json = "null";
            else {
                error_json = json_value_to_text(*er);
            }
        }
        if (const Json* rv = parsed.get("result")) {
            result_val = json_value_to_text(*rv);
        }
        if (const Json* nc = parsed.get("nativeCalls"); nc && nc->is_array()) {
            for (size_t i = 0; i < nc->array.size(); ++i) {
                if (i) native_json += ",";
                native_json += json_value_to_text(nc->array[i]);
            }
        }
    }
    if (!trace_json_path.empty()) {
        // Write a completion trace from the readable adapter result.
        std::string trace = "{";
        trace += "\"traceFormat\":\"gtts-trace-v1\",\"harnessVersion\":\"20261217-gtts-g4-r1\",";
        trace += "\"engine\":\"readable\",\"adhoc_vm\":\"readable\",";
        trace += "\"module\":{\"path\":\"" + json_escape(module_path) + "\",\"sha256\":\"" + module_sha + "\"},";
        trace += "\"entry\":{\"frame\":null,\"name\":\"" + json_escape(fn.empty() ? "<root>" : fn) + "\"},";
        std::string input_args_json = "[";
        for (size_t i = 0; i < fixture_arg_json.size(); ++i) {
            if (i) input_args_json += ",";
            input_args_json += json_value_to_text(fixture_arg_json[i]);
        }
        input_args_json += "]";
        trace += "\"inputs\":{\"args\":" + input_args_json + "},";
        trace += "\"events\":[{\"seq\":0,\"kind\":\"boundary\",\"boundary\":\"completion\",\"thread\":{\"id\":1,\"state\":\"" +
                 std::string(ok ? "done" : "error") + "\",\"exception\":null},\"frames\":[],\"roots\":{\"globals\":{\"t\":\"nil\"},\"stacks\":[]},\"objects\":{},\"nativeCalls\":[" +
                 native_json + "],\"error\":" + error_json + "}],";
        trace += "\"result\":{\"ok\":" + std::string(ok ? "true" : "false") + ",\"value\":" + result_val + ",\"error\":" + error_json + "}}\n";
        std::ofstream tf(trace_json_path, std::ios::binary);
        tf << trace;
    }
    int exit_code = emit_result_json(ok, "readable", result_val, native_json, error_json, state_str);
    return ok ? exit_code : 1;
}
