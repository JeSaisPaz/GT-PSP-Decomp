// G2 C++ bridge tests: C ABI lifecycle, script fixture execution, object node
// identity/mutation, native callback and re-entry, error mapping and trace.

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "adhoc/gtts_bridge.hpp"

extern "C" int gtts_bridge_abi_fixture_smoke();

using namespace gtts_adhoc;

static int g_failures = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

struct NativeObservation {
    int calls = 0;
    int error_calls = 0;
    int echo_calls = 0;
    HObject* first_array = nullptr;
    uint64_t first_array_token = 0;
    std::vector<int> ints;
    std::vector<std::string> strings;
    std::vector<HObject*> array_nodes;
    HObject* echo_array = nullptr;
    HObject* echo_map = nullptr;
    HObject* echo_object = nullptr;
    std::string echo_string;
    int scalar_arg_calls = 0;
    int reentry_calls = 0;
    int leaf_calls = 0;
};

static NativeObservation g_obs;

static void install_resolver(GttsBridge& bridge, std::initializer_list<std::pair<const char*, GttsNativeId>> entries) {
    std::vector<std::pair<std::string, GttsNativeId>> table;
    for (const auto& e : entries) table.emplace_back(e.first, e.second);
    bridge.set_native_resolver([table](const std::string& name, GttsNativeId* out_id) {
        for (const auto& e : table) {
            if (e.first == name) {
                *out_id = e.second;
                return true;
            }
        }
        return false;
    });
}

static std::string scalar_string(const HValue& value) {
    if (value.string_ptr == nullptr || value.string_len == 0) {
        return {};
    }
    return std::string(value.string_ptr, value.string_len);
}

// 4-arg native ABI: void fn(HValue* out, NativeContext* ctx, int argc, HObject** argv).
static void native_bridge_call(HValue* out, NativeContext* ctx, int argc, HObject** argv) {
    if (ctx == nullptr || ctx->bridge == nullptr || argc != 4 || argv == nullptr) {
        if (ctx != nullptr) {
            ctx->set_error("E_ARGS", "bridge_call expects 4 arguments");
        }
        return;
    }
    if (argv[0] == nullptr || argv[1] == nullptr || argv[0]->token == 0 || argv[1]->token == 0) {
        ctx->set_error("E_OBJECT", "bridge_call expects object nodes");
        return;
    }
    const int arg_int = argv[2]->value.as_int();
    const std::string arg_string = scalar_string(argv[3]->value);
    if (g_obs.first_array == nullptr) {
        g_obs.first_array = argv[1];
        g_obs.first_array_token = argv[1]->token;
    } else if (g_obs.first_array != argv[1]) {
        ctx->set_error("E_IDENTITY", "array node pointer changed across calls");
        return;
    }
    // Re-enter the script method `twice` on the receiver argument.
    HValue arg_value{};
    arg_value.tag = HV_INT;
    arg_value.bits = static_cast<uint32_t>(arg_int);
    HValue method_result{};
    if (ctx->bridge->call_method(ctx->thread_id, argv[0], "twice", 1, &arg_value, &method_result) != 0) {
        ctx->set_error("E_REENTER", "script method call failed");
        return;
    }
    if (method_result.tag != HV_INT || method_result.as_int() != arg_int * 2) {
        ctx->set_error("E_REENTER_RESULT", "unexpected script method result");
        return;
    }
    // Mutate the stored array through the node's vtable trampoline.
    if (argv[1]->vtbl == nullptr || argv[1]->vtbl->array_push == nullptr ||
        argv[1]->vtbl->array_push(argv[1], &method_result) != 0) {
        ctx->set_error("E_MUTATE", "array vtable mutation failed");
        return;
    }
    g_obs.calls += 1;
    g_obs.ints.push_back(arg_int);
    g_obs.strings.push_back(arg_string);
    g_obs.array_nodes.push_back(argv[1]);
    if (out != nullptr) {
        *out = method_result;
    }
}

static void native_bridge_error(HValue* /*out*/, NativeContext* ctx, int /*argc*/, HObject** /*argv*/) {
    g_obs.error_calls += 1;
    if (ctx != nullptr) {
        ctx->set_error("E_BRIDGE", "bridge native failure");
    }
}

static void native_echo_object(HValue* out, NativeContext* ctx, int argc, HObject** argv) {
    g_obs.echo_calls += 1;
    if (ctx == nullptr || ctx->bridge == nullptr || argc != 4 || argv == nullptr) {
        if (ctx != nullptr) {
            ctx->set_error("E_ARGS", "echo_object expects 4 arguments");
        }
        return;
    }
    g_obs.echo_array = argv[0];
    g_obs.echo_map = argv[1];
    g_obs.echo_object = argv[3];
    g_obs.echo_string = scalar_string(argv[2]->value);
    HValue ninety_nine{};
    ninety_nine.tag = HV_INT;
    ninety_nine.bits = 99;
    if (argv[0]->vtbl->array_push(argv[0], &ninety_nine) != 0) {
        ctx->set_error("E_MUTATE", "echo array push failed");
        return;
    }
    HValue key = ctx->bridge->make_string("k");
    HValue val{};
    val.tag = HV_INT;
    val.bits = 42;
    if (argv[1]->vtbl->map_insert(argv[1], &key, &val) != 0) {
        ctx->set_error("E_MUTATE", "echo map insert failed");
        return;
    }
    if (out != nullptr) {
        *out = argv[0]->value;
    }
}

static void native_scalar_noop(HValue* out, NativeContext* ctx, int argc, HObject** argv) {
    if (ctx == nullptr || argc != 1 || argv == nullptr || argv[0] == nullptr || argv[0]->token != 0) {
        if (ctx != nullptr) ctx->set_error("E_ARGS", "scalar_noop expects one scalar");
        return;
    }
    g_obs.scalar_arg_calls += 1;
    if (out != nullptr) {
        HValue v{};
        v.tag = HV_NIL;
        *out = v;
    }
}

static GttsModuleId g_reentry_module = -1;

static void native_reentry(HValue* out, NativeContext* ctx, int argc, HObject** argv) {
    g_obs.reentry_calls += 1;
    if (ctx == nullptr || ctx->bridge == nullptr || argc != 0 || argv != nullptr) {
        if (ctx != nullptr) {
            ctx->set_error("E_ARGS", "reentry expects no arguments");
        }
        return;
    }
    HValue helper_result{};
    if (ctx->bridge->call_function(ctx->thread_id, g_reentry_module, "helper", 0, nullptr, &helper_result) != 0) {
        ctx->set_error("E_REENTER", "nested script function failed");
        return;
    }
    if (helper_result.tag != HV_INT || helper_result.as_int() != 6) {
        ctx->set_error("E_REENTER_RESULT", "unexpected helper result");
        return;
    }
    HValue result{};
    result.tag = HV_INT;
    result.bits = 7;
    if (out != nullptr) {
        *out = result;
    }
}

static void native_leaf(HValue* out, NativeContext* ctx, int argc, HObject** /*argv*/) {
    g_obs.leaf_calls += 1;
    if (ctx == nullptr || argc != 0) {
        if (ctx != nullptr) {
            ctx->set_error("E_ARGS", "leaf expects no arguments");
        }
        return;
    }
    HValue result{};
    result.tag = HV_INT;
    result.bits = 5;
    if (out != nullptr) {
        *out = result;
    }
}

static void test_fixture_main() {
    NativeObservation baseline;
    g_obs = baseline;
    BridgeConfig config{};
    config.backend = GttsObjectBackend::RecompiledGuest32;
    config.trace_enabled = true;
    config.trace_objects = false;
    GttsBridge bridge(config);
    CHECK(bridge.valid());
    CHECK(bridge.register_native("bridge_call", 7, native_bridge_call));
    CHECK(bridge.register_native("bridge_error", 8, native_bridge_error));
    CHECK(bridge.register_native("echo_object", 20, native_echo_object));
    install_resolver(bridge, {{"bridge_call", 7}, {"bridge_error", 8}, {"echo_object", 20}});

    const std::string fixture = std::string(GT_REPO_ROOT) + "/runtime/adhoc/tests/fixtures/bridge_main.adc";
    const int32_t module = bridge.load_module_file(fixture.c_str());
    CHECK(module >= 0);
    CHECK(bridge.module_find_entry(module, "twice"));
    CHECK(!bridge.module_find_entry(module, "missing_method"));

    uint32_t thread = 0;
    CHECK(bridge.create_root_thread(module, 0, nullptr, &thread) == 0);
    HValue result{};
    int32_t state = -1;
    const int32_t rc = bridge.run_thread(thread, &result, &state);
    if (rc != 0) {
        std::fprintf(stderr, "bridge_main run failed: %s\n", bridge.last_error_code().c_str());
    }
    CHECK(rc == 0);
    CHECK(state == GTTS_THREAD_RETURNED);
    CHECK(result.tag == HV_INT);
    CHECK(result.as_int() == 10);
    // Returned threads remain resumable/alive until Done/Error; error below maps to dead.
    CHECK(bridge.thread_is_alive(thread));

    CHECK(g_obs.calls == 2);
    CHECK(g_obs.ints == std::vector<int>({21, 5}));
    CHECK(g_obs.strings == std::vector<std::string>({"hello", "world"}));
    CHECK(g_obs.first_array != nullptr);
    CHECK(g_obs.first_array_token != 0);
    CHECK(g_obs.first_array == bridge.arena().node_for_token(g_obs.first_array_token));
    CHECK(g_obs.array_nodes.size() == 2 && g_obs.array_nodes[0] == g_obs.array_nodes[1]);
    // The array was mutated through the native-held node; VM sees two items 42 and 10.
    uint32_t count = 0;
    CHECK(g_obs.first_array->vtbl->array_count(g_obs.first_array, &count) == 0);
    CHECK(count == 2);
    HValue item0{};
    HValue item1{};
    CHECK(g_obs.first_array->vtbl->array_get(g_obs.first_array, 0, &item0) == 0);
    CHECK(g_obs.first_array->vtbl->array_get(g_obs.first_array, 1, &item1) == 0);
    CHECK(item0.tag == HV_INT && item0.as_int() == 42);
    CHECK(item1.tag == HV_INT && item1.as_int() == 10);

    // Recompiled backend nodes carry a stable guest-arena offset/pointer.
    CHECK(g_obs.first_array->guest_node != nullptr);
    CHECK(bridge.arena().guest_arena_base() != nullptr);
    CHECK(bridge.arena().guest_arena_size() >= 64);
    CHECK(bridge.arena().node_count() >= 2);

    // Trace records ordered native ids/args and instruction events.
    const auto& trace = bridge.trace();
    std::vector<TraceRecord> native_events;
    bool saw_instruction = false;
    for (const auto& ev : trace) {
        if (ev.kind == GTTS_TRACE_NATIVE_CALL) {
            native_events.push_back(ev);
        } else if (ev.kind == GTTS_TRACE_INSTRUCTION) {
            saw_instruction = true;
        }
    }
    CHECK(saw_instruction);
    CHECK(native_events.size() >= 2);
    if (native_events.size() >= 2) {
        CHECK(native_events[0].native_id == 7);
        CHECK(native_events[0].native_name == "bridge_call");
        CHECK(native_events[0].args.find("int:21") != std::string::npos);
        CHECK(native_events[0].detail.find("result=int:42") != std::string::npos);
        CHECK(native_events[1].native_id == 7);
        CHECK(native_events[1].args.find("int:5") != std::string::npos);
        CHECK(native_events[1].detail.find("result=int:10") != std::string::npos);
    }
    CHECK(bridge.native_call_count() == 2);
    CHECK(bridge.instruction_count() > 0);
}

static void test_allocated_objects_and_identity() {
    BridgeConfig config{};
    config.backend = GttsObjectBackend::Native64;
    config.trace_enabled = true;
    GttsBridge bridge(config);
    CHECK(bridge.valid());
    CHECK(bridge.register_native("echo_object", 20, native_echo_object));
    install_resolver(bridge, {{"echo_object", 20}});
    g_obs = NativeObservation{};

    HValue array = bridge.new_array();
    HValue map = bridge.new_map();
    HValue string_value = bridge.make_string("abc");
    HValue object = bridge.new_object("Thing");
    CHECK(array.is_object());
    CHECK(map.is_object());
    CHECK(string_value.tag == HV_STRING);
    CHECK(object.is_object());
    CHECK(array.object->guest_node == nullptr);  // Native64 backend: host layout only.
    CHECK(array.object->token != 0);
    CHECK(array.object == bridge.arena().node_for_token(array.object->token));
    CHECK(bridge.arena().node_for_token(map.object->token) == map.object);
    CHECK(bridge.arena().node_for_token(object.object->token) == object.object);
    HValue int_value = bridge.make_int(7);
    CHECK(bridge.array_push(array.object, int_value) == 0);
    uint32_t count = 0;
    CHECK(array.object->vtbl->array_count(array.object, &count) == 0);
    CHECK(count == 1);

    HValue args[4] = {array, map, string_value, object};
    HValue out{};
    CHECK(bridge.invoke_native_direct(0, 20, "echo_object", 4, args, &out) == 0);
    CHECK(g_obs.echo_calls == 1);
    CHECK(g_obs.echo_array == array.object);
    CHECK(g_obs.echo_map == map.object);
    CHECK(g_obs.echo_object == object.object);
    CHECK(g_obs.echo_string == "abc");
    CHECK(out.tag == HV_OBJECT && out.object == array.object);

    // Native mutations through the same object nodes are visible through the VM.
    CHECK(array.object->vtbl->array_count(array.object, &count) == 0);
    CHECK(count == 2);
    HValue last{};
    CHECK(array.object->vtbl->array_get(array.object, 1, &last) == 0);
    CHECK(last.tag == HV_INT && last.as_int() == 99);

    HValue key = bridge.make_string("k");
    HValue map_value{};
    bool found = false;
    map_value = bridge.map_get(map.object, key, &found);
    CHECK(found);
    CHECK(map_value.tag == HV_INT && map_value.as_int() == 42);

    std::string graph = bridge.object_graph(array);
    CHECK(graph.find("array") != std::string::npos);
    CHECK(graph.find("int:99") != std::string::npos);

    std::string text;
    CHECK(bridge.value_to_string(int_value, &text));
    CHECK(text == "7");
    bool equal = false;
    CHECK(bridge.value_equal(bridge.make_int(7), int_value, &equal));
    CHECK(equal);

    bool saw_echo = false;
    for (const auto& ev : bridge.trace()) {
        if (ev.kind == GTTS_TRACE_NATIVE_CALL && ev.native_id == 20) {
            saw_echo = true;
        }
    }
    CHECK(saw_echo);
}

static void test_error_and_yield_fixtures() {
    g_obs = NativeObservation{};
    BridgeConfig config{};
    config.trace_enabled = true;
    GttsBridge bridge(config);
    CHECK(bridge.valid());
    CHECK(bridge.register_native("bridge_error", 8, native_bridge_error));
    install_resolver(bridge, {{"bridge_error", 8}});

    const std::string error_fixture =
        std::string(GT_REPO_ROOT) + "/runtime/adhoc/tests/fixtures/bridge_error.adc";
    const int32_t error_module = bridge.load_module_file(error_fixture.c_str());
    CHECK(error_module >= 0);
    uint32_t error_thread = 0;
    CHECK(bridge.create_root_thread(error_module, 0, nullptr, &error_thread) == 0);
    HValue result{};
    int32_t state = -1;
    CHECK(bridge.run_thread(error_thread, &result, &state) == -1);
    CHECK(state == GTTS_THREAD_ERROR);
    CHECK(bridge.last_error_code() == "E_BRIDGE");
    CHECK(bridge.last_error().thread_id == error_thread);
    CHECK(g_obs.error_calls == 1);
    CHECK(!bridge.errors().empty());
    if (!bridge.errors().empty()) {
        CHECK(bridge.errors().back().code == "E_BRIDGE");
        CHECK(bridge.errors().back().message.find("bridge native failure") != std::string::npos);
    }
    GttsError thread_err{};
    CHECK(bridge.thread_error(error_thread, &thread_err) == 1);
    CHECK(std::string(thread_err.code, strnlen(thread_err.code, sizeof(thread_err.code))) == "E_BRIDGE");
    CHECK(!bridge.thread_is_alive(error_thread));

    bool saw_error_native = false;
    for (const auto& ev : bridge.trace()) {
        if (ev.kind == GTTS_TRACE_NATIVE_CALL && ev.native_id == 8) {
            saw_error_native = true;
        }
    }
    CHECK(saw_error_native);

    const std::string yield_fixture =
        std::string(GT_REPO_ROOT) + "/runtime/adhoc/tests/fixtures/bridge_yield.adc";
    const int32_t yield_module = bridge.load_module_file(yield_fixture.c_str());
    CHECK(yield_module >= 0);
    uint32_t yield_thread = 0;
    CHECK(bridge.create_root_thread(yield_module, 0, nullptr, &yield_thread) == 0);
    int32_t step_state = -1;
    CHECK(bridge.step_thread(yield_thread, 2, &step_state) == 0);
    CHECK(step_state == GTTS_THREAD_YIELDED);
    HValue yielded{};
    CHECK(bridge.thread_result(yield_thread, &yielded) == 0);
    CHECK(yielded.tag == HV_INT && yielded.as_int() == 7);
    CHECK(bridge.notify_boundary(yield_thread) == 0);
    CHECK(bridge.resume_thread(yield_thread) == 0);
    HValue final_value{};
    int32_t final_state = -1;
    CHECK(bridge.run_thread(yield_thread, &final_value, &final_state) == 0);
    CHECK(final_state == GTTS_THREAD_RETURNED);
    CHECK(final_value.tag == HV_INT && final_value.as_int() == 9);
    bool saw_boundary = false;
    for (const auto& ev : bridge.trace()) {
        if (ev.kind == GTTS_TRACE_BOUNDARY) {
            saw_boundary = true;
        }
    }
    CHECK(saw_boundary);
}

static void test_group_and_curated_registration() {
    BridgeConfig config{};
    config.trace_enabled = false;
    GttsBridge bridge(config);
    CHECK(bridge.valid());
    CHECK(bridge.register_curated_native("gtts_fixture_native", 77));
    uint32_t thread = 0;
    const std::string yield_fixture =
        std::string(GT_REPO_ROOT) + "/runtime/adhoc/tests/fixtures/bridge_yield.adc";
    const int32_t module = bridge.load_module_file(yield_fixture.c_str());
    CHECK(module >= 0);
    CHECK(bridge.create_root_thread(module, 0, nullptr, &thread) == 0);
    uint32_t second = 0;
    CHECK(bridge.create_root_thread(module, 0, nullptr, &second) == 0);
    uint32_t threads[2] = {thread, second};
    std::vector<uint32_t> out_threads;
    std::vector<HValue> out_results;
    uint32_t pending = 0;
    uint32_t slices = 0;
    CHECK(bridge.run_group(threads, 2, 2, 10, &out_threads, &out_results, &pending, &slices) == 0);
    CHECK(out_threads.size() == 2);
    CHECK(out_results.size() == 2);
    CHECK(pending == 0);
    CHECK(slices >= 2);
    for (const auto& v : out_results) {
        CHECK(v.tag == HV_INT && v.as_int() == 9);
    }
}

static void test_require_sandbox_and_bounds() {
    const std::string fixtures = std::string(GT_REPO_ROOT) + "/runtime/adhoc/tests/fixtures/";
    auto run_require = [&](const char* fixture, const std::string& root, size_t max_bytes,
                           std::string& code_out, int32_t& state_out) {
        BridgeConfig config{};
        config.trace_enabled = false;
        config.module_root = root;
        config.max_module_bytes = max_bytes;
        GttsBridge bridge(config);
        CHECK(bridge.valid());
        const std::string path = fixtures + fixture;
        const int32_t module = bridge.load_module_file(path.c_str());
        CHECK(module >= 0);
        uint32_t thread = 0;
        CHECK(bridge.create_root_thread(module, 0, nullptr, &thread) == 0);
        HValue result{};
        state_out = -1;
        const int32_t rc = bridge.run_thread(thread, &result, &state_out);
        if (rc != 0) {
            code_out = bridge.last_error_code();
        } else {
            code_out.clear();
        }
    };
    std::string code;
    int32_t state = -1;
    // Relative require inside the configured root loads successfully.
    run_require("bridge_require_rel.adc", fixtures, 8u * 1024u * 1024u, code, state);
    CHECK(code.empty());
    CHECK(state == GTTS_THREAD_DONE);
    // Absolute host path is denied before opening.
    run_require("bridge_require_host.adc", fixtures, 8u * 1024u * 1024u, code, state);
    CHECK(state == GTTS_THREAD_ERROR);
    CHECK(code != "BAD_MAGIC");
    CHECK(code == "MODULE_NOT_FOUND");
    // Parent traversal is denied.
    run_require("bridge_require_traversal.adc", fixtures, 8u * 1024u * 1024u, code, state);
    CHECK(state == GTTS_THREAD_ERROR);
    CHECK(code == "MODULE_NOT_FOUND");
    // Empty module root denies all host module loads.
    run_require("bridge_require_rel.adc", "", 8u * 1024u * 1024u, code, state);
    CHECK(state == GTTS_THREAD_ERROR);
    CHECK(code == "MODULE_NOT_FOUND");
    // Byte cap rejects oversized host modules.
    run_require("bridge_require_rel.adc", fixtures, 32, code, state);
    CHECK(state == GTTS_THREAD_ERROR);
    CHECK(code == "MODULE_NOT_FOUND");
}

static void test_arg_validation_and_registration() {
    BridgeConfig config{};
    config.trace_enabled = false;
    GttsBridge bridge(config);
    CHECK(bridge.valid());
    CHECK(bridge.register_native("dup_a", 41, native_leaf));
    CHECK(bridge.register_native("dup_a", 41, native_leaf));
    CHECK(!bridge.register_native("dup_a", 42, native_leaf));
    CHECK(!bridge.register_native("dup_b", 41, native_leaf));
    const std::string fixture = std::string(GT_REPO_ROOT) + "/runtime/adhoc/tests/fixtures/bridge_yield.adc";
    const int32_t module = bridge.load_module_file(fixture.c_str());
    CHECK(module >= 0);
    uint32_t thread = 0;
    CHECK(bridge.create_root_thread(module, 1, nullptr, &thread) == -1);
    CHECK(bridge.last_error_code() == "BAD_ARG");
    CHECK(bridge.call_method(0, nullptr, "x", -1, nullptr, nullptr) == -1);
    CHECK(bridge.last_error_code() == "BAD_ARG");
    CHECK(bridge.create_entry_thread(module, "run", 1, nullptr, &thread) == -1);
    CHECK(bridge.last_error_code() == "BAD_ARG");
    uint32_t pending = 0;
    uint32_t slices = 0;
    std::vector<uint32_t> out_threads;
    std::vector<HValue> out_results;
    CHECK(bridge.run_group(nullptr, 2, 2, 10, &out_threads, &out_results, &pending, &slices) == -1);
    CHECK(bridge.last_error_code() == "BAD_ARG");
}

static void test_native_resolver_hook_denies_bare_name() {
    const std::string fixture = std::string(GT_REPO_ROOT) + "/runtime/adhoc/tests/fixtures/bridge_bare_native.adc";
    enum class Mode { NoHook, HookDeny, HookAllow };
    for (Mode mode : {Mode::NoHook, Mode::HookDeny, Mode::HookAllow}) {
        g_obs = NativeObservation{};
        BridgeConfig config{};
        config.trace_enabled = false;
        GttsBridge bridge(config);
        CHECK(bridge.valid());
        CHECK(bridge.register_native("denied_native", 91, native_leaf));
        std::vector<std::string> asked;
        if (mode != Mode::NoHook) {
            const bool allow = mode == Mode::HookAllow;
            // `allow` by value: the bridge keeps the resolver after this block ends.
            bridge.set_native_resolver([&asked, allow](const std::string& name, GttsNativeId* out_id) {
                asked.push_back(name);
                if (!allow || name != "denied_native") {
                    return false;
                }
                *out_id = 91;
                return true;
            });
        }
        const int32_t module = bridge.load_module_file(fixture.c_str());
        CHECK(module >= 0);
        uint32_t thread = 0;
        CHECK(bridge.create_root_thread(module, 0, nullptr, &thread) == 0);
        HValue result{};
        int32_t state = -1;
        const int32_t rc = bridge.run_thread(thread, &result, &state);
        if (mode != Mode::NoHook) {
            CHECK(std::find(asked.begin(), asked.end(), "denied_native") != asked.end());
        }
        if (mode != Mode::HookAllow) {
            CHECK(rc != 0);
            CHECK(state == GTTS_THREAD_ERROR);
            CHECK(g_obs.leaf_calls == 0);
        } else {
            CHECK(rc == 0);
            CHECK(state == GTTS_THREAD_DONE);
            CHECK(g_obs.leaf_calls == 1);
        }
    }
}

static void test_scalar_argument_pool_reclaims() {
    g_obs = NativeObservation{};
    BridgeConfig config{};
    config.trace_enabled = false;
    GttsBridge bridge(config);
    CHECK(bridge.valid());
    CHECK(bridge.register_native("scalar_noop", 92, native_scalar_noop));
    install_resolver(bridge, {{"scalar_noop", 92}});
    const std::string fixture = std::string(GT_REPO_ROOT) + "/runtime/adhoc/tests/fixtures/bridge_scalar_stress.adc";
    const int32_t module = bridge.load_module_file(fixture.c_str());
    CHECK(module >= 0);
    uint32_t thread = 0;
    CHECK(bridge.create_root_thread(module, 0, nullptr, &thread) == 0);
    HValue result{};
    int32_t state = -1;
    const int32_t rc = bridge.run_thread(thread, &result, &state);
    if (rc != 0) std::fprintf(stderr, "scalar stress failed: %s\n", bridge.last_error_code().c_str());
    CHECK(rc == 0);
    CHECK(state == GTTS_THREAD_RETURNED);
    CHECK(result.tag == HV_INT && result.as_int() == 1);
    CHECK(g_obs.scalar_arg_calls == 66000);
    CHECK(bridge.arena().scalar_node_count() < 128);
}

static void test_retained_hvalue_string_lifetime() {
    BridgeConfig config{};
    config.trace_enabled = false;
    GttsBridge bridge(config);
    CHECK(bridge.valid());
    HValue retained = bridge.make_string("keep-me", 7);
    CHECK(retained.tag == HV_STRING && retained.string_len == 7);
    // Retain more than 8 MiB of unique returned strings; each HValue owns its
    // bytes, so later results never invalidate earlier string pointers.
    std::vector<HValue> held;
    held.reserve(3000);
    for (int i = 0; i < 3000; i++) {
        const std::string chunk = std::to_string(i) + ":" + std::string(4080, 'x');
        HValue next = bridge.make_string(chunk.data(), static_cast<uint32_t>(chunk.size()));
        CHECK(next.tag == HV_STRING);
        held.push_back(next);
    }
    CHECK(bridge.arena().owned_string_bytes() > 8u * 1024u * 1024u);
    CHECK(bridge.arena().owned_string_count() >= 3001);
    CHECK(std::string(retained.string_ptr, retained.string_len) == "keep-me");
    CHECK(std::string(held.front().string_ptr, held.front().string_len).size() == held.front().string_len);
    held.clear();
    CHECK(bridge.arena().owned_string_count() == 1);
    CHECK(bridge.arena().owned_string_bytes() == retained.string_len);
    CHECK(std::string(retained.string_ptr, retained.string_len) == "keep-me");

    // Single strings larger than the former 8 MiB cap are owned and freed by
    // HValue lifetime too (no unbounded arena pool or eviction).
    std::string huge(9u * 1024u * 1024u, 'Q');
    HValue big = bridge.make_string(huge.data(), static_cast<uint32_t>(huge.size()));
    CHECK(big.tag == HV_STRING && big.string_len == huge.size());
    CHECK(std::string(retained.string_ptr, retained.string_len) == "keep-me");
    huge[0] = 'R';
    HValue big2 = bridge.make_string(huge.data(), static_cast<uint32_t>(huge.size()));
    CHECK(big2.tag == HV_STRING && big2.string_len == huge.size());
    CHECK(std::string(big.string_ptr, big.string_len)[0] == 'Q');
    CHECK(std::string(big2.string_ptr, big2.string_len)[0] == 'R');
    CHECK(bridge.arena().owned_string_bytes() >= 18u * 1024u * 1024u);
    big = HValue{};
    big2 = HValue{};
    CHECK(bridge.arena().owned_string_count() == 1);
    CHECK(std::string(retained.string_ptr, retained.string_len) == "keep-me");
}

static void test_deep_reentry() {
    g_obs = NativeObservation{};
    BridgeConfig config{};
    config.trace_enabled = false;
    GttsBridge bridge(config);
    CHECK(bridge.valid());
    CHECK(bridge.register_native("reentry", 30, native_reentry));
    CHECK(bridge.register_native("leaf", 31, native_leaf));
    install_resolver(bridge, {{"reentry", 30}, {"leaf", 31}});
    const std::string fixture = std::string(GT_REPO_ROOT) + "/runtime/adhoc/tests/fixtures/bridge_reentry.adc";
    const int32_t module = bridge.load_module_file(fixture.c_str());
    CHECK(module >= 0);
    g_reentry_module = module;
    uint32_t thread = 0;
    CHECK(bridge.create_entry_thread(module, "run", 0, nullptr, &thread) == 0);
    HValue result{};
    int32_t state = -1;
    const int32_t rc = bridge.run_thread(thread, &result, &state);
    if (rc != 0) {
        std::fprintf(stderr, "bridge_reentry run failed: %s\n", bridge.last_error_code().c_str());
    }
    CHECK(rc == 0);
    CHECK(state == GTTS_THREAD_RETURNED);
    CHECK(result.tag == HV_INT && result.as_int() == 7);
    CHECK(g_obs.reentry_calls == 1);
    CHECK(g_obs.leaf_calls == 1);
    g_reentry_module = -1;
}

int main() {
    CHECK(gtts_bridge_abi_fixture_smoke() == 0);
    test_fixture_main();
    test_allocated_objects_and_identity();
    test_error_and_yield_fixtures();
    test_group_and_curated_registration();
    test_require_sandbox_and_bounds();
    test_arg_validation_and_registration();
    test_deep_reentry();
    test_native_resolver_hook_denies_bare_name();
    test_scalar_argument_pool_reclaims();
    test_retained_hvalue_string_lifetime();
    if (g_failures != 0) {
        std::fprintf(stderr, "gtts_bridge_tests: %d failure(s)\n", g_failures);
        return 1;
    }
    std::printf("gtts_bridge_tests: ok\n");
    return 0;
}
