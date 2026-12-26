// G2 C++ runtime bridge for the GTTS Adhoc VM C ABI.
//
// This layer owns the per-object ABI nodes and adapts the game native ABI
// `void fn(HValue* out, NativeContext* ctx, int argc, HObject** argv)` to the
// token-based `gtts_vm.h` host callbacks. VM object tokens remain the identity
// across the ABI; the arena maps each token to exactly one target-ABI node.
//
// Target backend boundary (N5):
//  - RecompiledGuest32: nodes live in a fixed guest arena slab and carry a
//    32-bit guest offset (`guest_node`), matching the guest pointer model used
//    by the recompiled game natives.
//  - Native64: nodes use host-layout pointers and typed host structs; shared
//    bridge code never assumes a guest 32-bit layout.
#ifndef GT_ADHOC_GTTS_BRIDGE_HPP
#define GT_ADHOC_GTTS_BRIDGE_HPP

#include <cstddef>
#include <cstdint>
#include <deque>
#include <memory>
#include <string>
#include <functional>
#include <limits>
#include <unordered_map>
#include <vector>

#include "gtts_vm.h"

namespace gtts_adhoc {

enum class GttsObjectBackend {
    RecompiledGuest32,
    Native64,
};

enum HValueTag : uint32_t {
    HV_NIL = GTTS_VALUE_NIL,
    HV_VOID = GTTS_VALUE_VOID,
    HV_BOOL = GTTS_VALUE_BOOL,
    HV_INT = GTTS_VALUE_INT,
    HV_UINT = GTTS_VALUE_UINT,
    HV_LONG = GTTS_VALUE_LONG,
    HV_ULONG = GTTS_VALUE_ULONG,
    HV_FLOAT = GTTS_VALUE_FLOAT,
    HV_DOUBLE = GTTS_VALUE_DOUBLE,
    HV_STRING = GTTS_VALUE_STRING,
    HV_SYMBOL = GTTS_VALUE_SYMBOL,
    HV_OBJECT = GTTS_VALUE_OBJECT,
    HV_EXCEPTION = GTTS_VALUE_EXCEPTION,
};

struct HObject;
class GttsObjectArena;
class GttsBridge;

struct HValue {
    uint32_t tag = HV_NIL;
    uint32_t flags = 0;
    uint64_t bits = 0;
    const char* string_ptr = nullptr;
    uint32_t string_len = 0;
    uint32_t reserved = 0;
    HObject* object = nullptr;
    // Owns copied string/symbol/void/exception bytes for returned HValues.
    // Copies share storage; storage lives until the last HValue copy dies, so
    // returned string_ptr values are never invalidated by later bridge calls.
    std::shared_ptr<const std::string> string_owner;

    bool is_object() const { return tag == HV_OBJECT && object != nullptr; }
    int32_t as_int() const { return static_cast<int32_t>(static_cast<uint32_t>(bits)); }
    int64_t as_long() const { return static_cast<int64_t>(bits); }
    double as_double() const { return static_cast<double>(bits); }
};

struct GttsNodeVTable {
    uint32_t (*kind)(HObject*);
    int (*array_count)(HObject*, uint32_t* out_count);
    int (*array_get)(HObject*, uint32_t index, HValue* out);
    int (*array_set)(HObject*, uint32_t index, const HValue* value);
    int (*array_push)(HObject*, const HValue* value);
    int (*map_count)(HObject*, uint32_t* out_count);
    int (*map_get)(HObject*, const HValue* key, HValue* out, int* found);
    int (*map_insert)(HObject*, const HValue* key, const HValue* value);
    int (*get_attr)(HObject*, const char* name, HValue* out, int* found);
    int (*set_attr)(HObject*, const char* name, const HValue* value);
};

// One target-ABI node per VM object. `value` is populated for scalar wrapper
// nodes passed to natives; object nodes have `value.tag == HV_OBJECT` and
// `value.object == this` so a native can read either representation.
struct HObject {
    HValue value;
    const GttsNodeVTable* vtbl = nullptr;
    GttsObjectArena* arena = nullptr;
    uint64_t token = 0;
    uint32_t kind = 0;
    uint32_t refcount = 0;
    uint8_t* guest_node = nullptr;   // recompiled backend slab entry (null on Native64)
    uint32_t guest_offset = 0;
};

class GttsObjectArena {
public:
    GttsObjectArena(GttsObjectBackend backend, GttsVm* vm);
    ~GttsObjectArena();
    GttsObjectArena(const GttsObjectArena&) = delete;
    GttsObjectArena& operator=(const GttsObjectArena&) = delete;

    GttsObjectBackend backend() const { return backend_; }
    GttsVm* vm() const { return vm_; }

    // Returns the unique node for a VM object token, querying the VM for its
    // kind on first sight. Pointer identity is stable for the arena lifetime.
    HObject* node_for_token(uint64_t token);

    // Converts between VM values and ABI values/nodes. `from_gtts` copies
    // string bytes into arena-owned storage so returned HValue strings have a
    // stable lifetime; `from_gtts_borrowed` forwards the caller's pointer for
    // call-scoped argument wrappers. `to_gtts` copies into `scratch`.
    HValue from_gtts(const GttsValue& value);
    HValue from_gtts_borrowed(const GttsValue& value);
    GttsValue to_gtts(const HValue& value, std::string& scratch);
    // Number of live string bytes / owned HValue string allocations across
    // the process (diagnostic; strings are freed when their HValue copies die).
    size_t owned_string_bytes() const;
    size_t owned_string_count() const;
    static constexpr size_t max_owned_string_bytes() { return std::numeric_limits<size_t>::max(); }

    // Call-scoped scalar-argument wrapper node. Nodes are taken from a reusable
    // pool and must be returned with release_scalar_nodes() when the native
    // callback returns; pointers are only valid during that callback.
    HObject* make_scalar_node(const HValue& value);
    void release_scalar_nodes(const std::vector<HObject*>& nodes);
    size_t scalar_node_count() const { return scalar_slots_.size(); }

    // Object vtable trampoline entry points (used by the runtime-installed
    // vtable table and by C++ natives).
    int array_count(HObject* object, uint32_t* out_count);
    HValue array_get(HObject* object, uint32_t index);
    int array_set(HObject* object, uint32_t index, const HValue& value);
    int array_push(HObject* object, const HValue& value);
    int map_insert(HObject* object, const HValue& key, const HValue& value);
    bool map_get(HObject* object, const HValue& key, HValue* out);
    bool get_attr(HObject* object, const char* name, HValue* out);
    int set_attr(HObject* object, const char* name, const HValue& value);

    const GttsNodeVTable* node_vtable() const;

    size_t node_count() const { return nodes_.size(); }
    void* guest_arena_base() const { return guest_arena_.empty() ? nullptr : const_cast<uint8_t*>(guest_arena_.data()); }
    size_t guest_arena_size() const { return guest_arena_.size(); }

private:
    HObject* allocate_node(uint64_t token, uint32_t kind);

    GttsObjectBackend backend_;
    GttsVm* vm_ = nullptr;
    std::unordered_map<uint64_t, std::unique_ptr<HObject>> nodes_;
    std::vector<uint8_t> guest_arena_;
    struct ScalarSlot {
        HObject node{};
    };
    std::deque<ScalarSlot> scalar_slots_;
    std::vector<size_t> scalar_free_;
    std::unordered_map<const HObject*, size_t> scalar_slot_index_;
};

struct NativeContext {
    GttsBridge* bridge = nullptr;
    uint32_t thread_id = 0;
    GttsNativeId native_id = 0;
    std::string error_code;
    std::string error_message;

    void set_error(const char* code, const char* message) {
        error_code = code ? code : "NATIVE_ERROR";
        error_message = message ? message : "native failure";
    }
    bool has_error() const { return !error_code.empty(); }
};

// Exact 4-arg game/native ABI adapted onto the VM host callback table.
using Ctx = NativeContext;
using NativeFn = void (*)(HValue* out, NativeContext* ctx, int argc, HObject** argv);

struct NativeEntry {
    GttsNativeId id = 0;
    NativeFn fn = nullptr;
    bool curated = false;
    std::string name;
};

struct TraceRecord {
    uint64_t seq = 0;
    uint32_t kind = 0;
    uint32_t thread = 0;
    uint32_t native_id = 0;
    uint32_t opcode = 0;
    std::string native_name;
    std::string args;
    std::string detail;
};

struct ErrorRecord {
    uint32_t thread_id = 0;
    std::string code;
    std::string message;
    uint32_t pc = 0;
    uint32_t line = 0;
};

struct BridgeConfig {
    GttsObjectBackend backend = GttsObjectBackend::RecompiledGuest32;
    // Production default: tracing off unless explicitly enabled for tests/bench.
    bool trace_enabled = false;
    bool trace_objects = false;
    uint32_t max_instructions_per_step = 0;
    // Host module root for REQUIRE; empty denies all host module loads.
    std::string module_root;
    // Runtime dispatch (game route) resolves absolute `/scripts/...` loads the
    // way the mounted guest VFS does; standalone/direct fixtures keep the
    // EBOOT fresh-VM behaviour where leading-slash paths are rejected.
    bool allow_absolute_module_paths = false;
    // Byte cap for modules loaded via the host REQUIRE callback (default 8 MiB).
    size_t max_module_bytes = 8u * 1024u * 1024u;
};

class GttsBridge {
public:
    explicit GttsBridge(const BridgeConfig& config = {});
    ~GttsBridge();
    GttsBridge(const GttsBridge&) = delete;
    GttsBridge& operator=(const GttsBridge&) = delete;

    GttsVm* vm() const { return vm_; }
    GttsObjectArena& arena() { return *arena_; }
    const GttsObjectArena& arena() const { return *arena_; }
    bool valid() const { return vm_ != nullptr; }

    // Configure/replace the REQUIRE sandbox root (canonicalized; empty disables).
    void set_module_root(const std::string& root);
    const std::string& module_root() const { return module_root_; }

    // Kernel-mediated native resolver (required for execution). Both resolve
    // and direct invoke go through this hook built from the mod grant and the
    // module's IMPORT set; the returned id must be a registered native with a
    // fn. A bridge with no resolver installed DENIES all native resolution and
    // invocation (no global-name fallback). The hook is bridge-wide and
    // receives only the resolved name, so construct one GttsBridge per resolved
    // mod profile/grant (REQUIRE-loaded helper modules inherit that grant).
    using NativeResolver = std::function<bool(const std::string&, GttsNativeId*)>;
    void set_native_resolver(NativeResolver resolver);

    // Optional observer invoked with each successful host REQUIRE bytes load
    // (used by runtime dispatch to register nested route-trace modules/frames).
    using ModuleLoadObserver = std::function<void(const std::string&, const uint8_t*, uint32_t)>;
    void set_module_load_observer(ModuleLoadObserver observer);

    // Modules.
    int32_t load_module_file(const char* path, GttsModuleId* out_module = nullptr);
    int32_t load_module_bytes(const uint8_t* bytes, uint32_t len, GttsModuleId* out_module = nullptr);
    bool module_find_entry(GttsModuleId module, const char* name) const;

    // Threads.
    int32_t create_root_thread(GttsModuleId module, uint32_t argc = 0, const HValue* argv = nullptr,
                               uint32_t* out_thread = nullptr);
    int32_t create_entry_thread(GttsModuleId module, const char* entry, uint32_t argc = 0,
                                const HValue* argv = nullptr, uint32_t* out_thread = nullptr);
    int32_t step_thread(uint32_t thread, uint32_t budget, int32_t* out_state = nullptr);
    int32_t run_thread(uint32_t thread, HValue* out_result = nullptr, int32_t* out_state = nullptr);
    int32_t run_group(const uint32_t* threads, uint32_t count, uint32_t slice_budget, uint32_t max_slices,
                      std::vector<uint32_t>* out_threads, std::vector<HValue>* out_results,
                      uint32_t* out_pending = nullptr, uint32_t* out_slices = nullptr);
    int32_t thread_state(uint32_t thread, int32_t* out_state = nullptr);
    int32_t thread_result(uint32_t thread, HValue* out_result = nullptr);
    bool thread_is_alive(uint32_t thread);
    int32_t thread_error(uint32_t thread, GttsError* out_error = nullptr);
    int32_t resume_thread(uint32_t thread);
    int32_t notify_boundary(uint32_t thread);

    // Frame calls / native re-entry.
    int32_t call_method(uint32_t thread_id, HObject* receiver, const char* name, int argc,
                        const HValue* argv, HValue* out_value = nullptr);
    int32_t call_function(uint32_t thread_id, GttsModuleId module, const char* name, int argc,
                          const HValue* argv, HValue* out_value = nullptr);
    int32_t call_frame(uint32_t thread_id, GttsModuleId module, const char* entry, HObject* receiver_or_null,
                       int argc, const HValue* argv, HValue* out_value = nullptr);

    // Values and objects.
    HValue make_nil();
    HValue make_bool(bool value);
    HValue make_int(int32_t value);
    HValue make_double(double value);
    HValue make_string(const char* utf8, uint32_t len);
    HValue make_string(const std::string& text) { return make_string(text.data(), static_cast<uint32_t>(text.size())); }
    HValue make_symbol(const std::string& text);
    HValue new_array();
    HValue new_map();
    HValue new_object(const char* class_name = nullptr);
    HValue new_scope(const char* name);
    HValue array_get(HObject* object, uint32_t index);
    int32_t array_push(HObject* object, const HValue& value);
    HValue map_get(HObject* object, const HValue& key, bool* found = nullptr);
    int32_t map_insert(HObject* object, const HValue& key, const HValue& value);
    bool get_attr(HObject* object, const char* name, HValue* out);
    int32_t set_attr(HObject* object, const char* name, const HValue& value);
    std::string object_graph(const HValue& root);
    bool value_to_string(const HValue& value, std::string* out);
    bool value_equal(const HValue& a, const HValue& b, bool* out_equal);

    // Host native table / direct invocation.
    bool register_native(const char* name, GttsNativeId id, NativeFn fn);
    bool register_curated_native(const char* name, GttsNativeId id);
    int32_t invoke_native_direct(uint32_t thread_id, GttsNativeId id, const char* name, int argc,
                                 const HValue* argv, HValue* out_value = nullptr);

    // Diagnostics.
    const GttsError& last_error() const { return last_error_; }
    std::string last_error_code() const;
    const std::vector<TraceRecord>& trace() const { return trace_; }
    void clear_trace() { trace_.clear(); }
    const std::vector<ErrorRecord>& errors() const { return errors_; }
    void clear_errors() { errors_.clear(); }
    size_t native_call_count() const;
    uint64_t instruction_count() const;
    bool last_error_caught() const { return last_error_.caught != 0; }

private:
    friend struct BridgeHostThunks;

    void record_error(const GttsError& error);
    int32_t fail_with(const GttsError& error);
    int32_t fail_bad_arg(const char* message);
    bool validate_args(int argc, const HValue* argv);

    GttsVm* vm_ = nullptr;
    std::unique_ptr<GttsObjectArena> arena_;
    std::unordered_map<std::string, NativeEntry> natives_by_name_;
    std::unordered_map<GttsNativeId, NativeEntry> natives_by_id_;
    std::deque<std::string> owned_strings_;
    std::string out_scratch_;
    std::vector<TraceRecord> trace_;
    std::vector<ErrorRecord> errors_;
    GttsError last_error_{};
    std::string module_root_;
    bool allow_absolute_module_paths_ = false;
    size_t max_module_bytes_ = 8u * 1024u * 1024u;
    NativeResolver native_resolver_;
    ModuleLoadObserver module_load_observer_;
};

}  // namespace gtts_adhoc

#endif  // GT_ADHOC_GTTS_BRIDGE_HPP
