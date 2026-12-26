// G5 standalone Adhoc benchmark: gt_adhoc_bench <module.adc> [--vm gtts|readable]
// [--fn <entry>] [--iters N] [--warmup N] [--json] [--budget-us U] [--cost-model PATH].
// Emits the canonical gtts-bench-v1 JSON through the gtts-vm C ABI (gtts) or the
// readable C VM adapter (readable, wall time only; counts/cost/result null).
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

#include "adhoc/gtts_redirect.hpp"
#include "gtts_vm.h"

namespace {

constexpr const char* kSchema = "gtts-bench-v1";
constexpr const char* kNote = "estimated VM script CPU time; native body time excluded";

struct Options {
    std::string module_path;
    std::string vm = "gtts";
    std::string fn = "bench";
    uint32_t iters = 10;
    uint32_t warmup = 2;
    bool json = false;
    bool has_budget = false;
    double budget_us = 0.0;
    std::string cost_model;
    bool cost_model_explicit = false;
};

[[noreturn]] void usage(int code) {
    std::fprintf(stderr,
                 "usage: gt_adhoc_bench <module.adc> [--vm gtts|readable] [--fn <name>] [--iters N] "
                 "[--warmup N] [--json] [--budget-us U] [--cost-model PATH]\n");
    std::exit(code);
}

bool parse_u32(const char* text, uint32_t* out) {
    if (text == nullptr || *text == '\0') return false;
    char* end = nullptr;
    unsigned long v = std::strtoul(text, &end, 10);
    if (end == nullptr || *end != '\0' || v > 0xfffffffful) return false;
    *out = static_cast<uint32_t>(v);
    return true;
}

Options parse_args(int argc, char** argv) {
    Options o;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--vm" || a == "--engine") {
            if (++i >= argc) usage(2);
            std::string v = argv[i];
            if (v != "gtts" && v != "readable") {
                std::fprintf(stderr, "gt_adhoc_bench: --vm must be gtts or readable\n");
                std::exit(2);
            }
            o.vm = v;
        } else if (a == "--fn") {
            if (++i >= argc) usage(2);
            o.fn = argv[i];
        } else if (a == "--iters") {
            if (++i >= argc || !parse_u32(argv[i], &o.iters) || o.iters == 0) usage(2);
        } else if (a == "--warmup") {
            if (++i >= argc || !parse_u32(argv[i], &o.warmup)) usage(2);
        } else if (a == "--json") {
            o.json = true;
        } else if (a == "--budget-us") {
            if (++i >= argc) usage(2);
            char* end = nullptr;
            double v = std::strtod(argv[i], &end);
            if (end == nullptr || *end != '\0' || !std::isfinite(v) || v < 0.0) usage(2);
            o.has_budget = true;
            o.budget_us = v;
        } else if (a == "--cost-model") {
            if (++i >= argc) usage(2);
            o.cost_model = argv[i];
            o.cost_model_explicit = true;
        } else if (a == "--help" || a == "-h") {
            usage(0);
        } else if (!a.empty() && a[0] == '-') {
            std::fprintf(stderr, "gt_adhoc_bench: unknown option %s\n", a.c_str());
            std::exit(2);
        } else if (o.module_path.empty()) {
            o.module_path = a;
        } else {
            std::fprintf(stderr, "gt_adhoc_bench: unexpected argument %s\n", a.c_str());
            std::exit(2);
        }
    }
    if (o.module_path.empty()) usage(2);
    return o;
}

std::string default_cost_model_path() {
#ifdef GTTS_BENCH_DEFAULT_COST_MODEL
    return GTTS_BENCH_DEFAULT_COST_MODEL;
#else
    return "runtime/bench/cost_model.json";
#endif
}

std::string json_escape(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (unsigned char c : s) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (c < 0x20) {
                    char b[8];
                    std::snprintf(b, sizeof(b), "\\u%04x", c);
                    out += b;
                } else {
                    out.push_back(static_cast<char>(c));
                }
        }
    }
    return out;
}

std::string canonical_escape(const std::string& s) {
    std::string out;
    for (char c : s) {
        switch (c) {
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default: out.push_back(c);
        }
    }
    return out;
}

std::string fmt_f64(double v) {
    char buf[64];
    if (!std::isfinite(v)) v = 0.0;
    std::snprintf(buf, sizeof(buf), "%.6f", v);
    return buf;
}

std::string read_file(const std::string& path, bool* ok) {
    std::ifstream f(path, std::ios::binary);
    if (!f) {
        *ok = false;
        return {};
    }
    std::string data((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    *ok = true;
    return data;
}

uint64_t fnv1a64(const std::string& bytes) {
    uint64_t h = 0xcbf29ce484222325ull;
    for (unsigned char b : bytes) {
        h ^= static_cast<uint64_t>(b);
        h *= 0x100000001b3ull;
    }
    return h;
}

uint32_t fnv1a32(const char* name) {
    uint32_t h = 0x811c9dc5u;
    if (name != nullptr) {
        for (const unsigned char* p = reinterpret_cast<const unsigned char*>(name); *p; ++p) {
            h ^= *p;
            h *= 0x01000193u;
        }
    }
    return h == 0 ? 1u : h;
}

const char* os_name() {
#if defined(__linux__)
    return "linux";
#elif defined(_WIN32)
    return "windows";
#elif defined(__APPLE__)
    return "macos";
#else
    return "unknown";
#endif
}

const char* arch_name() {
#if defined(__x86_64__) || defined(_M_X64)
    return "x86_64";
#elif defined(__aarch64__) || defined(_M_ARM64)
    return "aarch64";
#elif defined(__i386__) || defined(_M_IX86)
    return "x86";
#else
    return "unknown";
#endif
}

const char* build_profile_name() {
#ifdef NDEBUG
    return "release";
#else
    return "debug";
#endif
}

std::string host_name() {
    const char* h = std::getenv("HOSTNAME");
    if (h == nullptr || *h == '\0') return "unknown";
    return h;
}

std::string extract_json_string(const std::string& text, const std::string& key) {
    const std::string needle = "\"" + key + "\"";
    size_t at = text.find(needle);
    if (at == std::string::npos) return "unknown";
    at = text.find(':', at + needle.size());
    if (at == std::string::npos) return "unknown";
    at = text.find('"', at + 1);
    if (at == std::string::npos) return "unknown";
    std::string out;
    for (size_t i = at + 1; i < text.size(); ++i) {
        char c = text[i];
        if (c == '"') break;
        if (c == '\\' && i + 1 < text.size()) {
            char e = text[++i];
            if (e == 'n') out.push_back('\n');
            else if (e == 'r') out.push_back('\r');
            else if (e == 't') out.push_back('\t');
            else out.push_back(e);
        } else {
            out.push_back(c);
        }
    }
    return out.empty() ? std::string("unknown") : out;
}

struct TimingSummary {
    double min = 0.0;
    double mean = 0.0;
    double p50 = 0.0;
    double p95 = 0.0;
    double p99 = 0.0;
};

double percentile(const std::vector<double>& sorted, double p) {
    if (sorted.empty()) return 0.0;
    const double rank = std::ceil((p / 100.0) * static_cast<double>(sorted.size()));
    size_t idx = rank > 0.0 ? static_cast<size_t>(rank) - 1u : 0u;
    if (idx >= sorted.size()) idx = sorted.size() - 1u;
    return sorted[idx];
}

TimingSummary summarize(const std::vector<double>& samples) {
    TimingSummary s{};
    if (samples.empty()) return s;
    std::vector<double> sorted = samples;
    std::sort(sorted.begin(), sorted.end());
    double total = 0.0;
    for (double v : samples) total += v;
    s.min = sorted.front();
    s.mean = total / static_cast<double>(samples.size());
    s.p50 = percentile(sorted, 50.0);
    s.p95 = percentile(sorted, 95.0);
    s.p99 = percentile(sorted, 99.0);
    return s;
}

// ---- deterministic fake host matching rust/gtts-vm/src/bench.rs BenchHost ----

int32_t bench_resolve(void*, GttsVm*, const char* name, GttsNativeId* out_id) {
    if (out_id == nullptr) return -1;
    *out_id = fnv1a32(name);
    return 1;
}

int32_t bench_invoke(void*, GttsVm*, uint32_t, GttsNativeId, const char* name, GttsValue* out,
                     int32_t argc, const GttsValue* argv, GttsError* out_error) {
    if (name != nullptr && (std::strcmp(name, "bench_error") == 0 || std::strncmp(name, "error", 5) == 0)) {
        if (out_error != nullptr) {
            std::memset(out_error, 0, sizeof(*out_error));
            std::snprintf(out_error->code, sizeof(out_error->code), "%s", "NATIVE_ERROR");
            std::snprintf(out_error->message, sizeof(out_error->message), "%s", "bench native failure");
        }
        return -1;
    }
    int32_t total = 0;
    for (int32_t i = 0; i < argc; ++i) {
        const GttsValue& v = argv[i];
        if (v.tag == GTTS_VALUE_INT || v.tag == GTTS_VALUE_UINT || v.tag == GTTS_VALUE_BOOL) {
            total = static_cast<int32_t>(static_cast<uint32_t>(total) +
                                         static_cast<uint32_t>(static_cast<int32_t>(static_cast<uint32_t>(v.bits))));
        } else if (v.tag == GTTS_VALUE_LONG || v.tag == GTTS_VALUE_ULONG) {
            total = static_cast<int32_t>(static_cast<uint32_t>(total) + static_cast<uint32_t>(v.bits));
        }
    }
    if (out != nullptr) {
        std::memset(out, 0, sizeof(*out));
        out->tag = GTTS_VALUE_INT;
        out->bits = static_cast<uint32_t>(total);
    }
    return 0;
}

int32_t bench_load_module(void*, GttsVm*, const char*, uint8_t**, uint32_t*, GttsError*) { return 0; }
void bench_free_bytes(void*, uint8_t*, uint32_t) {}
void bench_trace_cb(void*, GttsVm*, const GttsTraceEvent*) {}
void bench_error_cb(void*, GttsVm*, uint32_t, const GttsError*) {}
int32_t bench_register_native(void*, GttsVm*, const char*, uint32_t) { return 0; }

GttsHostAbi make_host_abi() {
    GttsHostAbi abi{};
    abi.abi_version = GTTS_VM_ABI_VERSION_NUMBER;
    abi.struct_size = static_cast<uint32_t>(sizeof(GttsHostAbi));
    abi.user = nullptr;
    abi.resolve_native = bench_resolve;
    abi.invoke_native = bench_invoke;
    abi.load_module = bench_load_module;
    abi.free_bytes = bench_free_bytes;
    abi.trace = bench_trace_cb;
    abi.error = bench_error_cb;
    abi.register_native = bench_register_native;
    return abi;
}

std::string gtts_error_text(const GttsError& err) {
    return std::string(err.code) + ": " + std::string(err.message);
}

std::string canonical_gtts_value(const GttsValue& v) {
    char buf[128];
    switch (v.tag) {
        case GTTS_VALUE_NIL: return "nil";
        case GTTS_VALUE_VOID: return "void";
        case GTTS_VALUE_BOOL: return v.bits ? "bool:true" : "bool:false";
        case GTTS_VALUE_INT:
            std::snprintf(buf, sizeof(buf), "int:%d", static_cast<int32_t>(static_cast<uint32_t>(v.bits)));
            return buf;
        case GTTS_VALUE_UINT:
            std::snprintf(buf, sizeof(buf), "uint:%u", static_cast<uint32_t>(v.bits));
            return buf;
        case GTTS_VALUE_LONG:
            std::snprintf(buf, sizeof(buf), "long:%lld", static_cast<long long>(static_cast<int64_t>(v.bits)));
            return buf;
        case GTTS_VALUE_ULONG:
            std::snprintf(buf, sizeof(buf), "ulong:%llu", static_cast<unsigned long long>(v.bits));
            return buf;
        case GTTS_VALUE_FLOAT:
            std::snprintf(buf, sizeof(buf), "float:%08x", static_cast<unsigned>(v.bits & 0xffffffffull));
            return buf;
        case GTTS_VALUE_DOUBLE:
            std::snprintf(buf, sizeof(buf), "double:%016llx", static_cast<unsigned long long>(v.bits));
            return buf;
        case GTTS_VALUE_STRING:
            return "string:" + canonical_escape(std::string(v.string_ptr ? v.string_ptr : "", v.string_len));
        case GTTS_VALUE_SYMBOL:
            return "symbol:" + canonical_escape(std::string(v.string_ptr ? v.string_ptr : "", v.string_len));
        case GTTS_VALUE_EXCEPTION:
            return "exception:" + canonical_escape(std::string(v.string_ptr ? v.string_ptr : "", v.string_len));
        case GTTS_VALUE_OBJECT:
            std::snprintf(buf, sizeof(buf), "ref:#%llu", static_cast<unsigned long long>(v.object));
            return buf;
        default: return "nil";
    }
}

const char* gtts_value_type(const GttsValue& v) {
    switch (v.tag) {
        case GTTS_VALUE_NIL: return "nil";
        case GTTS_VALUE_VOID: return "void";
        case GTTS_VALUE_BOOL: return "bool";
        case GTTS_VALUE_INT: return "int";
        case GTTS_VALUE_UINT: return "uint";
        case GTTS_VALUE_LONG: return "long";
        case GTTS_VALUE_ULONG: return "ulong";
        case GTTS_VALUE_FLOAT: return "float";
        case GTTS_VALUE_DOUBLE: return "double";
        case GTTS_VALUE_STRING: return "string";
        case GTTS_VALUE_SYMBOL: return "symbol";
        case GTTS_VALUE_OBJECT: return "object";
        case GTTS_VALUE_EXCEPTION: return "exception";
        default: return "nil";
    }
}

struct GttsOutcome {
    bool ok = false;
    GttsValue value{};
    GttsCostCounts counts{};
    std::string error_code;
    std::string error_message;
};

GttsOutcome invoke_gtts(GttsVm* vm, GttsModuleId module, bool use_root, const std::string& fn) {
    GttsOutcome out;
    GttsError err{};
    GttsValue value{};
    int32_t rc = 0;
    if (use_root) {
        GttsThreadId tid = 0;
        rc = gtts_vm_thread_create_root(vm, module, 0, nullptr, &tid, &err);
        if (rc == 0) {
            int32_t state = -1;
            for (int guard = 0; guard < 64; ++guard) {
                rc = gtts_vm_thread_run(vm, tid, &value, &state, &err);
                if (rc != 0 || state != GTTS_THREAD_YIELDED) break;
                rc = gtts_vm_thread_notify_boundary(vm, tid, &err);
                if (rc != 0) break;
                rc = gtts_vm_thread_resume(vm, tid, &err);
                if (rc != 0) break;
            }
            if (rc == 0 && state == GTTS_THREAD_ERROR) {
                GttsError terr{};
                gtts_vm_thread_get_error(vm, tid, &terr);
                out.error_code = terr.code;
                out.error_message = terr.message;
                return out;
            }
        }
    } else {
        rc = gtts_vm_call_function(vm, 0, module, fn.c_str(), 0, nullptr, &value, &err);
    }
    if (rc != 0) {
        out.error_code = err.code[0] ? err.code : "VM_ERROR";
        out.error_message = err.message;
        return out;
    }
    GttsError cerr{};
    if (gtts_vm_cost_counts(vm, &out.counts, &cerr) != 0) {
        out.error_code = cerr.code;
        out.error_message = cerr.message;
        return out;
    }
    out.ok = true;
    out.value = value;
    return out;
}

std::string emit_bench_json(const Options& o, const std::string& module_bytes,
                            const std::string& result_type, const std::string& result_canonical,
                            bool deterministic, const std::vector<double>& samples,
                            const GttsCostCounts* counts, const std::string& cost_json,
                            bool readable) {
    const TimingSummary t = summarize(samples);
    std::string out;
    out += "{\n";
    out += "  \"schema\": \"" + std::string(kSchema) + "\",\n";
    out += "  \"engine\": \"" + std::string(readable ? "readable" : "gtts") + "\",\n";
    char buf[256];
    std::snprintf(buf, sizeof(buf),
                  "  \"module\": {\"path\": \"%s\", \"hash\": \"fnv1a64:%016llx\", \"hash_algorithm\": \"fnv1a64\", \"bytes\": %zu},\n",
                  json_escape(o.module_path).c_str(),
                  static_cast<unsigned long long>(fnv1a64(module_bytes)), module_bytes.size());
    out += buf;
    out += "  \"function\": \"" + json_escape(o.fn.empty() ? "root" : o.fn) + "\",\n";
    out += "  \"iters\": " + std::to_string(o.iters) + ",\n";
    out += "  \"warmup\": " + std::to_string(o.warmup) + ",\n";
    out += "  \"host\": {\"os\": \"" + std::string(os_name()) + "\", \"arch\": \"" + std::string(arch_name()) +
           "\", \"hostname\": \"" + json_escape(host_name()) + "\", \"build_profile\": \"" +
           std::string(build_profile_name()) + "\", \"vm\": \"" + std::string(readable ? "readable" : "gtts-vm") +
           "\", \"version\": \"" + std::string(readable ? "readable-c" : "0.1.0") + "\"},\n";
    if (readable || counts == nullptr) {
        out += "  \"counts\": null,\n";
        out += "  \"diagnostics\": null,\n";
        out += "  \"deterministic\": " + std::string(deterministic ? "true" : "false") + ",\n";
        out += "  \"result\": null,\n";
    } else {
        std::snprintf(buf, sizeof(buf),
                      "  \"counts\": {\"instructions\": %llu, \"steps\": %llu, \"native_calls\": %llu, \"allocations\": %llu},\n",
                      static_cast<unsigned long long>(counts->instructions),
                      static_cast<unsigned long long>(counts->steps),
                      static_cast<unsigned long long>(counts->native_calls),
                      static_cast<unsigned long long>(counts->allocations));
        out += buf;
        std::snprintf(buf, sizeof(buf),
                      "  \"diagnostics\": {\"calls\": %llu, \"binary_ops\": %llu, \"attr_ops\": %llu, \"string_bytes\": %llu},\n",
                      static_cast<unsigned long long>(counts->calls),
                      static_cast<unsigned long long>(counts->binary_ops),
                      static_cast<unsigned long long>(counts->attr_ops),
                      static_cast<unsigned long long>(counts->string_bytes));
        out += buf;
        out += "  \"deterministic\": " + std::string(deterministic ? "true" : "false") + ",\n";
        out += "  \"result\": {\"type\": \"" + json_escape(result_type) + "\", \"canonical\": \"" +
               json_escape(result_canonical) + "\"},\n";
    }
    out += "  \"timing_us\": {\"min\": " + fmt_f64(t.min) + ", \"mean\": " + fmt_f64(t.mean) +
           ", \"p50\": " + fmt_f64(t.p50) + ", \"p95\": " + fmt_f64(t.p95) +
           ", \"p99\": " + fmt_f64(t.p99) + ", \"samples\": [";
    for (size_t i = 0; i < samples.size(); ++i) {
        if (i) out += ", ";
        out += fmt_f64(samples[i]);
    }
    out += "]},\n";
    out += "  \"cost\": " + cost_json + "\n";
    out += "}\n";
    return out;
}

int run_gtts(const Options& o, const std::string& module_bytes) {
    GttsVmConfig cfg{};
    cfg.struct_size = static_cast<uint32_t>(sizeof(GttsVmConfig));
    cfg.trace_enabled = 0;
    cfg.trace_objects = 0;
    cfg.max_instructions_per_step = 0;
    GttsHostAbi host = make_host_abi();
    GttsVm* vm = gtts_vm_create(&cfg, &host);
    if (vm == nullptr) {
        std::fprintf(stderr, "gt_adhoc_bench: failed to create gtts-vm\n");
        return 1;
    }
    std::string model_json;
    GttsCostModel* model = nullptr;
    std::string model_version = "unknown";
    std::string model_path = o.cost_model.empty() ? default_cost_model_path() : o.cost_model;
    bool ok_read = false;
    model_json = read_file(model_path, &ok_read);
    if (ok_read) {
        GttsError merr{};
        model = gtts_cost_model_parse(model_json.c_str(), &merr);
        if (model == nullptr) {
            std::fprintf(stderr, "gt_adhoc_bench: cost model error: %s\n", gtts_error_text(merr).c_str());
            gtts_vm_destroy(vm);
            return 2;
        }
        model_version = extract_json_string(model_json, "model_version");
    } else if (o.cost_model_explicit || o.has_budget) {
        std::fprintf(stderr, "gt_adhoc_bench: cost model not found at %s\n", model_path.c_str());
        gtts_vm_destroy(vm);
        return 2;
    }

    GttsError err{};
    GttsModuleId module = -1;
    if (gtts_vm_load_module_bytes(vm, reinterpret_cast<const uint8_t*>(module_bytes.data()),
                                  static_cast<uint32_t>(module_bytes.size()), &module, &err) != 0) {
        std::fprintf(stderr, "gt_adhoc_bench: load error: %s\n", gtts_error_text(err).c_str());
        if (model) gtts_cost_model_destroy(model);
        gtts_vm_destroy(vm);
        return 1;
    }
    const bool use_root = o.fn.empty() || o.fn == "root";
    for (uint32_t i = 0; i < o.warmup; ++i) {
        GttsOutcome warm = invoke_gtts(vm, module, use_root, o.fn);
        if (!warm.ok) {
            std::fprintf(stderr, "gt_adhoc_bench: warmup error: %s: %s\n", warm.error_code.c_str(),
                         warm.error_message.c_str());
            if (model) gtts_cost_model_destroy(model);
            gtts_vm_destroy(vm);
            return 1;
        }
    }
    std::vector<double> samples;
    samples.reserve(o.iters);
    bool deterministic = true;
    bool have_first = false;
    GttsCostCounts first_counts{};
    std::string first_type;
    std::string first_canonical;
    for (uint32_t i = 0; i < o.iters; ++i) {
        gtts_vm_reset_stats(vm);
        auto start = std::chrono::steady_clock::now();
        GttsOutcome res = invoke_gtts(vm, module, use_root, o.fn);
        auto end = std::chrono::steady_clock::now();
        double us = std::chrono::duration<double, std::micro>(end - start).count();
        if (!res.ok) {
            std::fprintf(stderr, "gt_adhoc_bench: run error: %s: %s\n", res.error_code.c_str(),
                         res.error_message.c_str());
            if (model) gtts_cost_model_destroy(model);
            gtts_vm_destroy(vm);
            return 1;
        }
        const std::string cur_type = gtts_value_type(res.value);
        const std::string cur_canonical = canonical_gtts_value(res.value);
        if (!have_first) {
            have_first = true;
            first_counts = res.counts;
            first_type = cur_type;
            first_canonical = cur_canonical;
        } else if (first_counts.instructions != res.counts.instructions ||
                   first_counts.steps != res.counts.steps ||
                   first_counts.native_calls != res.counts.native_calls ||
                   first_counts.allocations != res.counts.allocations ||
                   first_counts.calls != res.counts.calls ||
                   first_counts.binary_ops != res.counts.binary_ops ||
                   first_counts.attr_ops != res.counts.attr_ops ||
                   first_counts.string_bytes != res.counts.string_bytes ||
                   first_type != cur_type || first_canonical != cur_canonical) {
            deterministic = false;
        }
        samples.push_back(us);
    }
    std::string cost_json = "null";
    if (model != nullptr) {
        GttsCostEstimate est{};
        GttsError cerr{};
        if (gtts_cost_model_estimate(model, &first_counts, o.budget_us, o.has_budget ? 1 : 0, &est, &cerr) != 0) {
            std::fprintf(stderr, "gt_adhoc_bench: cost estimate error: %s\n", gtts_error_text(cerr).c_str());
            gtts_cost_model_destroy(model);
            gtts_vm_destroy(vm);
            return 2;
        }
        std::string budget_s = o.has_budget ? fmt_f64(est.budget_us) : "null";
        std::string over_s = o.has_budget ? (est.over_budget != 0 ? "true" : "false") : "null";
        std::string within_s = o.has_budget ? (est.over_budget == 0 ? "true" : "false") : "null";
        cost_json = "{\"model_version\": \"" + json_escape(model_version) + "\", \"estimated_us\": " +
                    fmt_f64(est.script_us) + ", \"budget_us\": " + budget_s + ", \"over_budget\": " + over_s +
                    ", \"within_budget\": " + within_s + ", \"native_body_us\": " + fmt_f64(est.native_body_us) +
                    ", \"native_body_included\": " + (est.native_body_included ? "true" : "false") +
                    ", \"note\": \"" + json_escape(est.note ? est.note : kNote) + "\"}";
        gtts_cost_model_destroy(model);
    }
    std::string text = emit_bench_json(o, module_bytes, first_type, first_canonical, deterministic,
                                       samples, &first_counts, cost_json, false);
    gtts_vm_destroy(vm);
    if (o.json) {
        std::cout << text;
    } else {
        TimingSummary t = summarize(samples);
        std::printf("engine=gtts func=%s iters=%u instructions=%llu steps=%llu native_calls=%llu allocations=%llu "
                    "p50_us=%.3f p95_us=%.3f p99_us=%.3f deterministic=%s\n",
                    o.fn.c_str(), o.iters,
                    static_cast<unsigned long long>(first_counts.instructions),
                    static_cast<unsigned long long>(first_counts.steps),
                    static_cast<unsigned long long>(first_counts.native_calls),
                    static_cast<unsigned long long>(first_counts.allocations),
                    t.p50, t.p95, t.p99, deterministic ? "true" : "false");
    }
    return 0;
}

int run_readable(const Options& o, const std::string& module_bytes) {
    (void)module_bytes;
    gt::adhoc::ReadableRunRequest req{};
    req.module_path = o.module_path;
    req.entry = (o.fn == "root") ? std::string() : o.fn;
    req.argc = 0;
    req.argv_values = nullptr;
    req.trace = false;
    for (uint32_t i = 0; i < o.warmup; ++i) {
        gt::adhoc::ReadableRunResult r = gt::adhoc::run_readable_module(req);
        if (!r.ok) {
            std::fprintf(stderr, "gt_adhoc_bench: readable warmup error: %s: %s\n",
                         r.error_code.c_str(), r.error_message.c_str());
            return 1;
        }
    }
    std::vector<double> samples;
    samples.reserve(o.iters);
    for (uint32_t i = 0; i < o.iters; ++i) {
        auto start = std::chrono::steady_clock::now();
        gt::adhoc::ReadableRunResult r = gt::adhoc::run_readable_module(req);
        auto end = std::chrono::steady_clock::now();
        if (!r.ok) {
            std::fprintf(stderr, "gt_adhoc_bench: readable run error: %s: %s\n",
                         r.error_code.c_str(), r.error_message.c_str());
            return 1;
        }
        samples.push_back(std::chrono::duration<double, std::micro>(end - start).count());
    }
    std::string text = emit_bench_json(o, module_bytes, "", "", true, samples, nullptr, "null", true);
    if (o.json) {
        std::cout << text;
    } else {
        TimingSummary t = summarize(samples);
        std::printf("engine=readable func=%s iters=%u p50_us=%.3f p95_us=%.3f p99_us=%.3f deterministic=true\n",
                    o.fn.c_str(), o.iters, t.p50, t.p95, t.p99);
    }
    return 0;
}

}  // namespace

int main(int argc, char** argv) {
    const Options o = parse_args(argc, argv);
    bool ok = false;
    std::string module_bytes = read_file(o.module_path, &ok);
    if (!ok) {
        std::fprintf(stderr, "gt_adhoc_bench: cannot read %s\n", o.module_path.c_str());
        return 2;
    }
    if (o.vm == "readable") return run_readable(o, module_bytes);
    return run_gtts(o, module_bytes);
}
