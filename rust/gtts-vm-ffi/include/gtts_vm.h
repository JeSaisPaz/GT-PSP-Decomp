/*
 * gtts-vm C ABI (G2). Safe Rust core rust/gtts-vm behind a versioned C header.
 * MIT licensed.
 *
 * Threading: a GttsVm is single-threaded (callers serialize access); re-entrant
 * script calls from a native callback on the same thread are supported.
 */
#ifndef GTTS_VM_H
#define GTTS_VM_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define GTTS_VM_ABI_VERSION_MAJOR 1u
#define GTTS_VM_ABI_VERSION_MINOR 0u
#define GTTS_VM_ABI_VERSION_PATCH 0u
#define GTTS_VM_ABI_VERSION_NUMBER \
    ((GTTS_VM_ABI_VERSION_MAJOR << 16) | (GTTS_VM_ABI_VERSION_MINOR << 8) | GTTS_VM_ABI_VERSION_PATCH)

#define GTTS_ERROR_CODE_MAX 32u
#define GTTS_ERROR_MESSAGE_MAX 256u
#define GTTS_ERROR_FRAME_MAX 128u

typedef struct GttsVm GttsVm;

typedef int32_t GttsModuleId;
typedef uint32_t GttsThreadId;
typedef uint64_t GttsObjectId;
typedef uint32_t GttsNativeId;

/* ---- values -------------------------------------------------------------- */

enum GttsValueTag {
    GTTS_VALUE_NIL = 0,
    GTTS_VALUE_VOID = 1,
    GTTS_VALUE_BOOL = 2,
    GTTS_VALUE_INT = 3,
    GTTS_VALUE_UINT = 4,
    GTTS_VALUE_LONG = 5,
    GTTS_VALUE_ULONG = 6,
    GTTS_VALUE_FLOAT = 7,
    GTTS_VALUE_DOUBLE = 8,
    GTTS_VALUE_STRING = 9,
    GTTS_VALUE_SYMBOL = 10,
    GTTS_VALUE_OBJECT = 11,
    GTTS_VALUE_EXCEPTION = 12
};

typedef struct GttsValue {
    int32_t tag;              /* GttsValueTag */
    uint32_t flags;
    uint64_t bits;            /* numeric bit pattern / bool / void line */
    const char* string_ptr;   /* UTF-8 bytes for STRING/SYMBOL/VOID source/EXCEPTION */
    uint32_t string_len;
    uint32_t reserved0;
    GttsObjectId object;      /* opaque VM object token for OBJECT (0 = none) */
} GttsValue;

enum GttsObjectKind {
    GTTS_OBJECT_DEAD = 0,
    GTTS_OBJECT_ARRAY = 1,
    GTTS_OBJECT_MAP = 2,
    GTTS_OBJECT_SCOPE = 3,
    GTTS_OBJECT_INSTANCE = 4,
    GTTS_OBJECT_FUNCTION = 5,
    GTTS_OBJECT_BOUND_METHOD = 6,
    GTTS_OBJECT_BUILTIN = 7,
    GTTS_OBJECT_NATIVE = 8,
    GTTS_OBJECT_ELEMENT_PAIR = 9,
    GTTS_OBJECT_WEAK = 10
};

enum GttsThreadState {
    GTTS_THREAD_DONE = 0,
    GTTS_THREAD_RETURNED = 1,
    GTTS_THREAD_YIELDED = 2,
    GTTS_THREAD_RUNNING = 3,
    GTTS_THREAD_READY = 4,
    GTTS_THREAD_ERROR = 5
};

/* ---- errors / diagnostics ------------------------------------------------ */

typedef struct GttsError {
    char code[GTTS_ERROR_CODE_MAX];
    char message[GTTS_ERROR_MESSAGE_MAX];
    char frame[GTTS_ERROR_FRAME_MAX];
    uint32_t thread_id;
    uint32_t pc;
    uint32_t line;
    uint32_t caught;
} GttsError;

/* ---- trace --------------------------------------------------------------- */

enum GttsTraceKind {
    GTTS_TRACE_INSTRUCTION = 1,
    GTTS_TRACE_STATE = 2,
    GTTS_TRACE_NATIVE_CALL = 3,
    GTTS_TRACE_THREAD = 4,
    GTTS_TRACE_BOUNDARY = 5,
    GTTS_TRACE_ERROR = 6,
    GTTS_TRACE_OBJECT_GRAPH = 7
};

typedef struct GttsTraceEvent {
    uint64_t seq;
    uint32_t kind;
    uint32_t thread;
    uint32_t native_id;
    uint32_t opcode;
    const char* native_name; /* valid during callback only; may be NULL */
    const char* args;        /* canonical argument/result text; valid during callback */
    const char* detail;      /* canonical event detail text; valid during callback */
} GttsTraceEvent;

/* ---- host ABI callbacks -------------------------------------------------- */

typedef struct GttsHostAbi {
    uint32_t abi_version;
    uint32_t struct_size;
    void* user;
    /* Return 1 when resolved, 0 when unknown, negative on error. */
    int32_t (*resolve_native)(void* user, GttsVm* vm, const char* name, GttsNativeId* out_id);
    /* Exact game native ABI adaptation lives in the runtime bridge: the callback receives
       the ABI value arguments (object tokens map to stable ABI nodes) and returns the out
       value; a nonzero return maps to a native VM error. */
    int32_t (*invoke_native)(void* user, GttsVm* vm, uint32_t thread_id, GttsNativeId native_id,
                             const char* name, GttsValue* out, int32_t argc, const GttsValue* argv,
                             GttsError* out_error);
    /* Module loader for REQUIRE: return 1 with malloc'd bytes (free via free_bytes), 0 if absent. */
    int32_t (*load_module)(void* user, GttsVm* vm, const char* path, uint8_t** out_bytes,
                           uint32_t* out_len, GttsError* out_error);
    void (*free_bytes)(void* user, uint8_t* bytes, uint32_t len);
    void (*trace)(void* user, GttsVm* vm, const GttsTraceEvent* event);
    void (*error)(void* user, GttsVm* vm, uint32_t thread_id, const GttsError* error);
    /* Register a curated native into the single runtime native table. */
    int32_t (*register_native)(void* user, GttsVm* vm, const char* name, uint32_t native_id);
} GttsHostAbi;

typedef struct GttsVmConfig {
    uint32_t struct_size;
    uint32_t trace_enabled;
    uint32_t trace_objects;
    uint32_t max_instructions_per_step; /* 0 = unlimited */
} GttsVmConfig;

typedef struct GttsNativeSpec {
    uint32_t abi_version;
    const char* name;
    uint32_t native_id;
    int32_t argc; /* -1 = variadic */
    uint32_t flags;
} GttsNativeSpec;

/* ---- version / exports --------------------------------------------------- */

const char* gtts_vm_abi_version(void);
uint32_t gtts_vm_abi_version_number(void);
const char* gtts_vm_exported_operations(void);

/* ---- lifecycle / options / diagnostics ----------------------------------- */

GttsVm* gtts_vm_create(const GttsVmConfig* config, const GttsHostAbi* host_abi);
void gtts_vm_destroy(GttsVm* vm);
void gtts_vm_set_trace_options(GttsVm* vm, uint32_t enabled, uint32_t trace_objects);
void gtts_vm_set_budget(GttsVm* vm, uint32_t max_instructions_per_step);
int32_t gtts_vm_set_host_abi(GttsVm* vm, const GttsHostAbi* host_abi);
int32_t gtts_vm_last_error(GttsVm* vm, GttsError* out_error);
void gtts_vm_clear_error(GttsVm* vm);
int32_t gtts_vm_flush_trace(GttsVm* vm);
uint64_t gtts_vm_instruction_count(GttsVm* vm);
uint64_t gtts_vm_step_count(GttsVm* vm);
uint64_t gtts_vm_native_call_count(GttsVm* vm);
uint64_t gtts_vm_allocation_count(GttsVm* vm);
void gtts_vm_reset_stats(GttsVm* vm);

/* ---- modules ------------------------------------------------------------- */

int32_t gtts_vm_load_module_bytes(GttsVm* vm, const uint8_t* bytes, uint32_t len,
                                  GttsModuleId* out_module, GttsError* out_error);
int32_t gtts_vm_load_module_file(GttsVm* vm, const char* path, GttsModuleId* out_module,
                                 GttsError* out_error);
int32_t gtts_vm_module_find_entry(GttsVm* vm, GttsModuleId module, const char* name,
                                  int32_t* out_found, GttsError* out_error);

/* ---- threads / group ----------------------------------------------------- */

int32_t gtts_vm_thread_create_root(GttsVm* vm, GttsModuleId module, uint32_t argc,
                                   const GttsValue* argv, GttsThreadId* out_thread,
                                   GttsError* out_error);
int32_t gtts_vm_thread_create_entry(GttsVm* vm, GttsModuleId module, const char* entry,
                                    uint32_t argc, const GttsValue* argv,
                                    GttsThreadId* out_thread, GttsError* out_error);
int32_t gtts_vm_thread_step(GttsVm* vm, GttsThreadId thread, uint32_t budget,
                            int32_t* out_state, GttsError* out_error);
int32_t gtts_vm_thread_run(GttsVm* vm, GttsThreadId thread, GttsValue* out_result,
                           int32_t* out_state, GttsError* out_error);
int32_t gtts_vm_thread_get_state(GttsVm* vm, GttsThreadId thread, int32_t* out_state,
                                 GttsError* out_error);
int32_t gtts_vm_thread_get_result(GttsVm* vm, GttsThreadId thread, GttsValue* out_value,
                                  GttsError* out_error);
int32_t gtts_vm_thread_source(GttsVm* vm, GttsThreadId thread, char* out_buf, uint32_t cap,
                              uint32_t* out_len, GttsError* out_error);
int32_t gtts_vm_thread_is_alive(GttsVm* vm, GttsThreadId thread, int32_t* out_alive,
                                GttsError* out_error);
int32_t gtts_vm_thread_get_error(GttsVm* vm, GttsThreadId thread, GttsError* out_error);
int32_t gtts_vm_thread_resume(GttsVm* vm, GttsThreadId thread, GttsError* out_error);
int32_t gtts_vm_thread_notify_boundary(GttsVm* vm, GttsThreadId thread, GttsError* out_error);
int32_t gtts_vm_run_group(GttsVm* vm, const GttsThreadId* threads, uint32_t count,
                          uint32_t slice_budget, uint32_t max_slices,
                          GttsThreadId* out_result_threads, GttsValue* out_results,
                          uint32_t max_results, uint32_t* out_result_count,
                          uint32_t* out_pending_count, uint32_t* out_slices_used,
                          GttsError* out_error);

/* ---- frame call helper (native / VM callback re-entry) ------------------- */

int32_t gtts_vm_call_method(GttsVm* vm, GttsThreadId thread_id, const GttsValue* receiver,
                            const char* name, uint32_t argc, const GttsValue* argv,
                            GttsValue* out_value, GttsError* out_error);
int32_t gtts_vm_call_function(GttsVm* vm, GttsThreadId thread_id, GttsModuleId module,
                              const char* name, uint32_t argc, const GttsValue* argv,
                              GttsValue* out_value, GttsError* out_error);
int32_t gtts_vm_call_frame(GttsVm* vm, GttsThreadId thread_id, GttsModuleId module,
                           const char* entry, const GttsValue* receiver_or_null, uint32_t argc,
                           const GttsValue* argv, GttsValue* out_value, GttsError* out_error);

/* ---- values -------------------------------------------------------------- */

void gtts_vm_value_new_nil(GttsValue* out);
void gtts_vm_value_new_bool(GttsValue* out, int32_t value);
void gtts_vm_value_new_int(GttsValue* out, int32_t value);
void gtts_vm_value_new_uint(GttsValue* out, uint32_t value);
void gtts_vm_value_new_long(GttsValue* out, int64_t value);
void gtts_vm_value_new_ulong(GttsValue* out, uint64_t value);
void gtts_vm_value_new_float(GttsValue* out, float value);
void gtts_vm_value_new_double(GttsValue* out, double value);
int32_t gtts_vm_value_new_string(GttsVm* vm, const char* utf8, uint32_t len, GttsValue* out,
                                 GttsError* out_error);
int32_t gtts_vm_value_new_symbol(GttsVm* vm, const char* utf8, uint32_t len, GttsValue* out,
                                 GttsError* out_error);
int32_t gtts_vm_value_to_bool(GttsVm* vm, const GttsValue* value, int32_t* out_bool,
                              GttsError* out_error);
int32_t gtts_vm_value_to_int(GttsVm* vm, const GttsValue* value, int32_t* out_int,
                             GttsError* out_error);
int32_t gtts_vm_value_to_long(GttsVm* vm, const GttsValue* value, int64_t* out_long,
                              GttsError* out_error);
int32_t gtts_vm_value_to_double(GttsVm* vm, const GttsValue* value, double* out_double,
                                GttsError* out_error);
int32_t gtts_vm_value_to_string(GttsVm* vm, const GttsValue* value, char* out_buf,
                                uint32_t cap, uint32_t* out_len, GttsError* out_error);
int32_t gtts_vm_value_equal(GttsVm* vm, const GttsValue* a, const GttsValue* b,
                            int32_t* out_equal, GttsError* out_error);

/* ---- objects ------------------------------------------------------------- */

int32_t gtts_vm_new_array(GttsVm* vm, GttsValue* out_value, GttsError* out_error);
int32_t gtts_vm_new_map(GttsVm* vm, GttsValue* out_value, GttsError* out_error);
int32_t gtts_vm_new_object(GttsVm* vm, const char* class_name, GttsValue* out_value,
                           GttsError* out_error);
int32_t gtts_vm_new_scope(GttsVm* vm, const char* name, GttsValue* out_value,
                          GttsError* out_error);
int32_t gtts_vm_object_kind(GttsVm* vm, GttsObjectId object, uint32_t* out_kind,
                            GttsError* out_error);
int32_t gtts_vm_object_native_id(GttsVm* vm, GttsObjectId object, uint32_t* out_id,
                                 int32_t* out_bound, GttsError* out_error);
int32_t gtts_vm_object_retain(GttsVm* vm, GttsObjectId object, GttsError* out_error);
int32_t gtts_vm_object_release(GttsVm* vm, GttsObjectId object, int32_t* out_disposed,
                               GttsError* out_error);
int32_t gtts_vm_object_weak(GttsVm* vm, GttsObjectId object, GttsObjectId* out_weak,
                            GttsError* out_error);
int32_t gtts_vm_object_upgrade(GttsVm* vm, GttsObjectId weak, GttsObjectId* out_object,
                               int32_t* out_alive, GttsError* out_error);
int32_t gtts_vm_object_array_count(GttsVm* vm, GttsObjectId object, uint32_t* out_count,
                                   GttsError* out_error);
int32_t gtts_vm_object_array_get(GttsVm* vm, GttsObjectId object, uint32_t index,
                                 GttsValue* out_value, GttsError* out_error);
int32_t gtts_vm_object_array_set(GttsVm* vm, GttsObjectId object, uint32_t index,
                                 const GttsValue* value, GttsError* out_error);
int32_t gtts_vm_object_array_push(GttsVm* vm, GttsObjectId object, const GttsValue* value,
                                  GttsError* out_error);
int32_t gtts_vm_object_map_count(GttsVm* vm, GttsObjectId object, uint32_t* out_count,
                                 GttsError* out_error);
int32_t gtts_vm_object_map_get(GttsVm* vm, GttsObjectId object, const GttsValue* key,
                               GttsValue* out_value, int32_t* out_found, GttsError* out_error);
int32_t gtts_vm_object_map_insert(GttsVm* vm, GttsObjectId object, const GttsValue* key,
                                  const GttsValue* value, GttsError* out_error);
int32_t gtts_vm_object_get_attr(GttsVm* vm, GttsObjectId object, const char* name,
                                GttsValue* out_value, int32_t* out_found, GttsError* out_error);
int32_t gtts_vm_object_set_attr(GttsVm* vm, GttsObjectId object, const char* name,
                                const GttsValue* value, GttsError* out_error);
int32_t gtts_vm_object_graph(GttsVm* vm, const GttsValue* roots, uint32_t root_count,
                             char* out_buf, uint32_t cap, uint32_t* out_len,
                             GttsError* out_error);

/* ---- natives ------------------------------------------------------------- */

int32_t gtts_vm_resolve_native(GttsVm* vm, const char* name, GttsNativeId* out_id,
                               int32_t* out_found, GttsError* out_error);
int32_t gtts_vm_invoke_native(GttsVm* vm, GttsThreadId thread_id, GttsNativeId native_id,
                              const char* name, uint32_t argc, const GttsValue* argv,
                              GttsValue* out_value, GttsError* out_error);
int32_t gtts_vm_register_curated_native(GttsVm* vm, const GttsNativeSpec* spec,
                                        GttsError* out_error);
int32_t gtts_vm_validate_native_spec(const GttsNativeSpec* spec, GttsError* out_error);
int32_t gtts_vm_enumerate_natives(GttsVm* vm, char* out_buf, uint32_t cap, uint32_t* out_len,
                                  GttsError* out_error);

/* ---- cost model / per-frame budget estimation (G5) ----------------------- */

typedef struct GttsCostModel GttsCostModel;

typedef struct GttsCostCounts {
    uint64_t instructions;
    uint64_t steps;
    uint64_t native_calls;
    uint64_t allocations;
    uint64_t calls;
    uint64_t binary_ops;
    uint64_t attr_ops;
    uint64_t string_bytes;
} GttsCostCounts;

typedef struct GttsCostEstimate {
    double script_us;              /* estimated VM script CPU time; native body excluded */
    double native_body_us;         /* always 0 (not included) */
    double total_us;               /* equals script_us */
    double instructions_us;
    double steps_us;
    double native_calls_us;
    double allocations_us;
    double calls_us;
    double binary_ops_us;
    double attr_ops_us;
    double string_bytes_us;
    double base_us;
    double budget_us;              /* 0 when has_budget == 0 */
    int32_t has_budget;
    int32_t over_budget;           /* -1 when has_budget == 0, else 0/1 */
    int32_t native_body_included;  /* always 0 */
    const char* note;              /* static string, valid for program lifetime */
} GttsCostEstimate;

GttsCostModel* gtts_cost_model_parse(const char* json, GttsError* out_error);
GttsCostModel* gtts_cost_model_load_file(const char* path, GttsError* out_error);
void gtts_cost_model_destroy(GttsCostModel* model);
int32_t gtts_cost_model_estimate(const GttsCostModel* model, const GttsCostCounts* counts,
                                 double budget_us, int32_t has_budget, GttsCostEstimate* out,
                                 GttsError* out_error);
int32_t gtts_vm_cost_counts(GttsVm* vm, GttsCostCounts* out_counts, GttsError* out_error);

#ifdef __cplusplus
}
#endif

#endif /* GTTS_VM_H */
