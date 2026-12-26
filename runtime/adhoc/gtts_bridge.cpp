// C++ runtime bridge over the GTTS Adhoc VM C ABI (G2).

#include "adhoc/gtts_bridge.hpp"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <limits>
#include <string>
#include <vector>

namespace gtts_adhoc {

namespace {

std::string c_array_text(const char* data, size_t max_len) {
    if (data == nullptr) {
        return {};
    }
    size_t n = 0;
    while (n < max_len && data[n] != '\0') {
        ++n;
    }
    return std::string(data, n);
}

std::string c_error_code(const GttsError& err) {
    return c_array_text(err.code, sizeof(err.code));
}

std::string c_error_message(const GttsError& err) {
    return c_array_text(err.message, sizeof(err.message));
}

void fill_error_code(GttsError* err, const char* code, const char* message) {
    if (err == nullptr) {
        return;
    }
    std::memset(err->code, 0, sizeof(err->code));
    std::memset(err->message, 0, sizeof(err->message));
    std::memset(err->frame, 0, sizeof(err->frame));
    if (code != nullptr) {
        std::strncpy(err->code, code, sizeof(err->code) - 1);
    }
    if (message != nullptr) {
        std::strncpy(err->message, message, sizeof(err->message) - 1);
    }
}

void convert_args(const HValue* argv, int argc, GttsObjectArena& arena,
                  std::vector<GttsValue>& out, std::vector<std::string>& scratches) {
    const size_t n = argc > 0 && argv != nullptr ? static_cast<size_t>(argc) : 0;
    out.resize(n);
    scratches.resize(n);
    for (size_t i = 0; i < n; ++i) {
        out[i] = arena.to_gtts(argv[i], scratches[i]);
    }
}

constexpr size_t kMaxTraceRecords = 4096;
constexpr size_t kMaxErrorRecords = 4096;
constexpr size_t kMaxModulePathBytes = 4096;

bool safe_relative_module_path(const std::string& path) {
    if (path.empty() || path.size() > kMaxModulePathBytes) {
        return false;
    }
    if (path[0] == '/' || path[0] == '\\') {
        return false;
    }
    if (path.find(':') != std::string::npos || path.find('\\') != std::string::npos) {
        return false;
    }
    for (unsigned char c : path) {
        if (c < 0x20 || c == 0x7f) {
            return false;
        }
    }
    size_t start = 0;
    while (start <= path.size()) {
        size_t slash = path.find('/', start);
        const std::string part = slash == std::string::npos ? path.substr(start) : path.substr(start, slash - start);
        if (part.empty() || part == "." || part == "..") {
            return false;
        }
        if (slash == std::string::npos) {
            break;
        }
        start = slash + 1;
    }
    return true;
}

bool path_within_root(const std::filesystem::path& root, const std::filesystem::path& candidate) {
    auto ri = root.begin();
    auto ci = candidate.begin();
    for (; ri != root.end(); ++ri, ++ci) {
        if (ci == candidate.end() || *ci != *ri) {
            return false;
        }
    }
    return ci != candidate.end();  // candidate must be strictly under root
}

struct ScalarArgScope {
    GttsObjectArena* arena = nullptr;
    std::vector<HObject*> nodes;
    ~ScalarArgScope() {
        if (arena != nullptr) {
            arena->release_scalar_nodes(nodes);
        }
    }
};

}  // namespace

struct BridgeHostThunks {
    static int32_t resolve_native(void* user, GttsVm* /*vm*/, const char* name, GttsNativeId* out_id) {
        auto* bridge = static_cast<GttsBridge*>(user);
        if (bridge == nullptr || name == nullptr || out_id == nullptr) {
            return 0;
        }
        // No global-name fallback: a bridge without a kernel-mediated resolver
        // (built from the mod grant and IMPORT set) denies every lookup.
        if (!bridge->native_resolver_) {
            return 0;
        }
        GttsNativeId resolved = 0;
        if (!bridge->native_resolver_(name, &resolved)) {
            return 0;
        }
        auto by_id = bridge->natives_by_id_.find(resolved);
        if (by_id == bridge->natives_by_id_.end() || by_id->second.fn == nullptr) {
            return 0;
        }
        *out_id = resolved;
        return 1;
    }

    static int32_t invoke_native(void* user, GttsVm* /*vm*/, uint32_t thread_id, GttsNativeId native_id,
                                 const char* name, GttsValue* out, int32_t argc, const GttsValue* argv,
                                 GttsError* out_error) {
        auto* bridge = static_cast<GttsBridge*>(user);
        if (bridge == nullptr || bridge->arena_ == nullptr) {
            fill_error_code(out_error, "BAD_BRIDGE", "bridge is not initialized");
            return -1;
        }
        if (!bridge->native_resolver_) {
            fill_error_code(out_error, "NO_NATIVE", "native resolution denied (no mod resolver)");
            return -1;
        }
        GttsNativeId resolved = 0;
        const char* lookup_name = name != nullptr ? name : "";
        if (!bridge->native_resolver_(lookup_name, &resolved) || resolved != native_id) {
            fill_error_code(out_error, "NO_NATIVE", lookup_name[0] != '\0' ? lookup_name : "native denied");
            return -1;
        }
        auto id_it = bridge->natives_by_id_.find(native_id);
        if (id_it == bridge->natives_by_id_.end() || id_it->second.fn == nullptr) {
            fill_error_code(out_error, "NO_NATIVE", lookup_name[0] != '\0' ? lookup_name : "native not registered");
            return -1;
        }
        const NativeEntry entry = id_it->second;
        if (argc < 0 || (argc > 0 && argv == nullptr)) {
            fill_error_code(out_error, "BAD_ARG", "invalid native argument array");
            return -1;
        }
        ScalarArgScope scalar_scope{bridge->arena_.get(), {}};
        const size_t n = static_cast<size_t>(argc);
        std::vector<HObject*> node_args(n, nullptr);
        for (size_t i = 0; i < n; ++i) {
            const GttsValue& gv = argv[i];
            if (gv.tag == GTTS_VALUE_OBJECT) {
                node_args[i] = bridge->arena_->node_for_token(gv.object);
                if (node_args[i] == nullptr) {
                    fill_error_code(out_error, "BAD_OBJECT", "null object token");
                    return -1;
                }
            } else {
                // Scalar argument wrappers are call-scoped and come from a
                // reusable pool released by ScalarArgScope at callback return.
                HObject* wrapper = bridge->arena_->make_scalar_node(bridge->arena_->from_gtts_borrowed(gv));
                if (wrapper == nullptr) {
                    fill_error_code(out_error, "RESOURCE_LIMIT", "too many active scalar arguments");
                    return -1;
                }
                scalar_scope.nodes.push_back(wrapper);
                node_args[i] = wrapper;
            }
        }
        HValue out_value{};
        NativeContext ctx{};
        ctx.bridge = bridge;
        ctx.thread_id = thread_id;
        ctx.native_id = native_id;
        entry.fn(&out_value, &ctx, static_cast<int>(n), node_args.data());
        if (ctx.has_error()) {
            fill_error_code(out_error, ctx.error_code.c_str(), ctx.error_message.c_str());
            if (out_error != nullptr) {
                out_error->thread_id = thread_id;
            }
            return -1;
        }
        if (out != nullptr) {
            *out = bridge->arena_->to_gtts(out_value, bridge->out_scratch_);
        }
        return 0;
    }

    static int32_t load_module(void* user, GttsVm* /*vm*/, const char* path, uint8_t** out_bytes,
                               uint32_t* out_len, GttsError* out_error) {
        auto* bridge = static_cast<GttsBridge*>(user);
        if (bridge == nullptr || path == nullptr || out_bytes == nullptr || out_len == nullptr) {
            fill_error_code(out_error, "BAD_ARG", "bad load_module callback argument");
            return 0;
        }
        *out_bytes = nullptr;
        *out_len = 0;
        if (bridge->module_root_.empty()) {
            fill_error_code(out_error, "MODULE_SANDBOX", "host module root is not configured");
            return 0;
        }
        std::string relative(path);
        if (!relative.empty() && relative[0] == '/' && bridge->allow_absolute_module_paths_) {
            relative.erase(0, 1);
        }
        if (!safe_relative_module_path(relative)) {
            fill_error_code(out_error, "MODULE_PATH", "module path rejected by sandbox");
            return 0;
        }
        namespace fs = std::filesystem;
        std::error_code ec;
        const fs::path root_path = fs::path(bridge->module_root_);
        const fs::path candidate = fs::weakly_canonical(root_path / fs::path(relative), ec);
        if (ec || !path_within_root(root_path, candidate)) {
            fill_error_code(out_error, "MODULE_PATH", "module is outside the configured module root");
            return 0;
        }
        if (!fs::is_regular_file(candidate, ec) || ec) {
            fill_error_code(out_error, "MODULE_NOT_FOUND", relative.c_str());
            return 0;
        }
        std::ifstream file(candidate, std::ios::binary);
        if (!file) {
            fill_error_code(out_error, "MODULE_NOT_FOUND", relative.c_str());
            return 0;
        }
        const size_t cap = bridge->max_module_bytes_;
        std::vector<uint8_t> bytes;
        bytes.reserve(4096);
        char chunk[65536];
        while (file) {
            file.read(chunk, sizeof(chunk));
            const std::streamsize got = file.gcount();
            if (got > 0) {
                if (bytes.size() + static_cast<size_t>(got) > cap) {
                    fill_error_code(out_error, "MODULE_TOO_LARGE", "module exceeds configured byte cap");
                    return 0;
                }
                bytes.insert(bytes.end(), chunk, chunk + got);
            }
            if (file.eof()) {
                break;
            }
            if (file.bad()) {
                fill_error_code(out_error, "MODULE_IO", "module read failed");
                return 0;
            }
        }
        if (bytes.size() > std::numeric_limits<uint32_t>::max()) {
            fill_error_code(out_error, "MODULE_TOO_LARGE", "module exceeds uint32 length");
            return 0;
        }
        uint8_t* copy = static_cast<uint8_t*>(std::malloc(bytes.size()));
        if (copy == nullptr && !bytes.empty()) {
            fill_error_code(out_error, "OOM", "module allocation failed");
            return 0;
        }
        if (!bytes.empty()) {
            std::memcpy(copy, bytes.data(), bytes.size());
        }
        *out_bytes = copy;
        *out_len = static_cast<uint32_t>(bytes.size());
        if (bridge->module_load_observer_) {
            bridge->module_load_observer_(relative, bytes.data(), static_cast<uint32_t>(bytes.size()));
        }
        return 1;
    }

    static void free_bytes(void* /*user*/, uint8_t* bytes, uint32_t /*len*/) {
        std::free(bytes);
    }

    static void trace(void* user, GttsVm* /*vm*/, const GttsTraceEvent* event) {
        auto* bridge = static_cast<GttsBridge*>(user);
        if (bridge == nullptr || event == nullptr) {
            return;
        }
        TraceRecord record{};
        record.seq = event->seq;
        record.kind = event->kind;
        record.thread = event->thread;
        record.native_id = event->native_id;
        record.opcode = event->opcode;
        record.native_name = c_array_text(event->native_name, 4096);
        record.args = c_array_text(event->args, 4096);
        record.detail = c_array_text(event->detail, 4096);
        if (bridge->trace_.size() < kMaxTraceRecords) {
            bridge->trace_.push_back(std::move(record));
        }
    }

    static void error(void* user, GttsVm* /*vm*/, uint32_t thread_id, const GttsError* error) {
        auto* bridge = static_cast<GttsBridge*>(user);
        if (bridge == nullptr || error == nullptr) {
            return;
        }
        ErrorRecord record{};
        record.thread_id = thread_id;
        record.code = c_error_code(*error);
        record.message = c_error_message(*error);
        record.pc = error->pc;
        record.line = error->line;
        if (bridge->errors_.size() < kMaxErrorRecords) {
            bridge->errors_.push_back(std::move(record));
        }
    }

    static int32_t register_native(void* user, GttsVm* /*vm*/, const char* name, uint32_t native_id) {
        auto* bridge = static_cast<GttsBridge*>(user);
        if (bridge == nullptr || name == nullptr) {
            return -1;
        }
        const std::string name_str(name);
        auto existing = bridge->natives_by_name_.find(name_str);
        if (existing != bridge->natives_by_name_.end() && existing->second.id != native_id) {
            return -1;
        }
        auto by_id = bridge->natives_by_id_.find(native_id);
        if (by_id != bridge->natives_by_id_.end() && by_id->second.name != name_str) {
            return -1;
        }
        NativeEntry entry{};
        entry.id = native_id;
        entry.fn = by_id != bridge->natives_by_id_.end() ? by_id->second.fn : nullptr;
        entry.curated = true;
        entry.name = name_str;
        bridge->natives_by_name_[name_str] = entry;
        bridge->natives_by_id_[native_id] = entry;
        return 0;
    }

    static GttsHostAbi host_abi() {
        GttsHostAbi abi{};
        abi.abi_version = GTTS_VM_ABI_VERSION_NUMBER;
        abi.struct_size = static_cast<uint32_t>(sizeof(GttsHostAbi));
        abi.user = nullptr;
        abi.resolve_native = resolve_native;
        abi.invoke_native = invoke_native;
        abi.load_module = load_module;
        abi.free_bytes = free_bytes;
        abi.trace = trace;
        abi.error = error;
        abi.register_native = register_native;
        return abi;
    }
};

GttsBridge::GttsBridge(const BridgeConfig& config) {
    GttsHostAbi host = BridgeHostThunks::host_abi();
    host.user = this;
    GttsVmConfig vm_config{};
    vm_config.struct_size = static_cast<uint32_t>(sizeof(GttsVmConfig));
    vm_config.trace_enabled = config.trace_enabled ? 1u : 0u;
    vm_config.trace_objects = config.trace_objects ? 1u : 0u;
    vm_config.max_instructions_per_step = config.max_instructions_per_step;
    vm_ = gtts_vm_create(&vm_config, &host);
    if (vm_ != nullptr) {
        arena_ = std::make_unique<GttsObjectArena>(config.backend, vm_);
        allow_absolute_module_paths_ = config.allow_absolute_module_paths;
        max_module_bytes_ = config.max_module_bytes;
        if (!config.module_root.empty()) {
            set_module_root(config.module_root);
        }
    }
}

void GttsBridge::set_native_resolver(NativeResolver resolver) {
    native_resolver_ = std::move(resolver);
}

void GttsBridge::set_module_load_observer(ModuleLoadObserver observer) {
    module_load_observer_ = std::move(observer);
}

void GttsBridge::set_module_root(const std::string& root) {
    if (root.empty()) {
        module_root_.clear();
        return;
    }
    namespace fs = std::filesystem;
    std::error_code ec;
    fs::path canonical = fs::weakly_canonical(fs::path(root), ec);
    if (ec || canonical.empty()) {
        module_root_.clear();
        return;
    }
    module_root_ = canonical.lexically_normal().string();
}

GttsBridge::~GttsBridge() {
    arena_.reset();
    if (vm_ != nullptr) {
        gtts_vm_destroy(vm_);
        vm_ = nullptr;
    }
}

int32_t GttsBridge::fail_with(const GttsError& error) {
    last_error_ = error;
    return -1;
}

int32_t GttsBridge::fail_bad_arg(const char* message) {
    GttsError err{};
    fill_error_code(&err, "BAD_ARG", message != nullptr ? message : "bad argument");
    last_error_ = err;
    return -1;
}

bool GttsBridge::validate_args(int argc, const HValue* argv) {
    if (argc < 0) {
        fail_bad_arg("negative argc");
        return false;
    }
    if (argc > 0 && argv == nullptr) {
        fail_bad_arg("null argv with nonzero argc");
        return false;
    }
    return true;
}

void GttsBridge::record_error(const GttsError& error) {
    last_error_ = error;
}

std::string GttsBridge::last_error_code() const {
    return c_error_code(last_error_);
}

int32_t GttsBridge::load_module_bytes(const uint8_t* bytes, uint32_t len, GttsModuleId* out_module) {
    if (vm_ == nullptr) {
        return -1;
    }
    GttsModuleId module = -1;
    GttsError err{};
    const int32_t rc = gtts_vm_load_module_bytes(vm_, bytes, len, &module, &err);
    if (rc != 0) {
        return fail_with(err);
    }
    if (out_module != nullptr) {
        *out_module = module;
    }
    return module;
}

int32_t GttsBridge::load_module_file(const char* path, GttsModuleId* out_module) {
    if (vm_ == nullptr) {
        return -1;
    }
    GttsModuleId module = -1;
    GttsError err{};
    const int32_t rc = gtts_vm_load_module_file(vm_, path, &module, &err);
    if (rc != 0) {
        return fail_with(err);
    }
    if (out_module != nullptr) {
        *out_module = module;
    }
    return module;
}

bool GttsBridge::module_find_entry(GttsModuleId module, const char* name) const {
    if (vm_ == nullptr) {
        return false;
    }
    int32_t found = 0;
    GttsError err{};
    if (gtts_vm_module_find_entry(vm_, module, name, &found, &err) != 0) {
        return false;
    }
    return found != 0;
}

int32_t GttsBridge::create_root_thread(GttsModuleId module, uint32_t argc, const HValue* argv,
                                       uint32_t* out_thread) {
    if (!validate_args(static_cast<int>(argc), argv)) {
        return -1;
    }
    if (vm_ == nullptr || arena_ == nullptr) {
        return -1;
    }
    std::vector<GttsValue> args;
    std::vector<std::string> scratches;
    convert_args(argv, static_cast<int>(argc), *arena_, args, scratches);
    uint32_t thread = 0;
    GttsError err{};
    const int32_t rc = gtts_vm_thread_create_root(
        vm_, module, argc, args.empty() ? nullptr : args.data(), &thread, &err);
    if (rc != 0) {
        return fail_with(err);
    }
    if (out_thread != nullptr) {
        *out_thread = thread;
    }
    return 0;
}

int32_t GttsBridge::create_entry_thread(GttsModuleId module, const char* entry, uint32_t argc,
                                        const HValue* argv, uint32_t* out_thread) {
    if (!validate_args(static_cast<int>(argc), argv)) {
        return -1;
    }
    if (vm_ == nullptr || arena_ == nullptr) {
        return -1;
    }
    std::vector<GttsValue> args;
    std::vector<std::string> scratches;
    convert_args(argv, static_cast<int>(argc), *arena_, args, scratches);
    uint32_t thread = 0;
    GttsError err{};
    const int32_t rc = gtts_vm_thread_create_entry(
        vm_, module, entry, argc, args.empty() ? nullptr : args.data(), &thread, &err);
    if (rc != 0) {
        return fail_with(err);
    }
    if (out_thread != nullptr) {
        *out_thread = thread;
    }
    return 0;
}

int32_t GttsBridge::step_thread(uint32_t thread, uint32_t budget, int32_t* out_state) {
    GttsError err{};
    int32_t state = -1;
    const int32_t rc = gtts_vm_thread_step(vm_, thread, budget, &state, &err);
    if (rc != 0) {
        return fail_with(err);
    }
    if (out_state != nullptr) {
        *out_state = state;
    }
    return 0;
}

int32_t GttsBridge::run_thread(uint32_t thread, HValue* out_result, int32_t* out_state) {
    GttsValue value{};
    int32_t state = -1;
    GttsError err{};
    const int32_t rc = gtts_vm_thread_run(vm_, thread, &value, &state, &err);
    if (out_state != nullptr) {
        *out_state = state;
    }
    if (rc != 0) {
        return fail_with(err);
    }
    if (out_result != nullptr && arena_ != nullptr) {
        *out_result = arena_->from_gtts(value);
    }
    return 0;
}

int32_t GttsBridge::run_group(const uint32_t* threads, uint32_t count, uint32_t slice_budget,
                              uint32_t max_slices, std::vector<uint32_t>* out_threads,
                              std::vector<HValue>* out_results, uint32_t* out_pending,
                              uint32_t* out_slices) {
    if (vm_ == nullptr || arena_ == nullptr) {
        return -1;
    }
    if (count > 0 && threads == nullptr) {
        return fail_bad_arg("null threads with nonzero count");
    }
    const uint32_t cap = count > 0 ? count : 1;
    std::vector<GttsThreadId> out_ids(cap, 0);
    std::vector<GttsValue> out_values(cap);
    uint32_t result_count = 0;
    uint32_t pending = 0;
    uint32_t slices = 0;
    GttsError err{};
    const int32_t rc = gtts_vm_run_group(vm_, threads, count, slice_budget, max_slices,
                                         out_ids.data(), out_values.data(), cap, &result_count,
                                         &pending, &slices, &err);
    if (rc != 0) {
        return fail_with(err);
    }
    if (out_pending != nullptr) {
        *out_pending = pending;
    }
    if (out_slices != nullptr) {
        *out_slices = slices;
    }
    if (out_threads != nullptr) {
        out_threads->assign(out_ids.begin(), out_ids.begin() + result_count);
    }
    if (out_results != nullptr) {
        out_results->clear();
        for (uint32_t i = 0; i < result_count; ++i) {
            out_results->push_back(arena_->from_gtts(out_values[i]));
        }
    }
    return 0;
}

int32_t GttsBridge::thread_state(uint32_t thread, int32_t* out_state) {
    int32_t state = -1;
    GttsError err{};
    const int32_t rc = gtts_vm_thread_get_state(vm_, thread, &state, &err);
    if (rc != 0) {
        return fail_with(err);
    }
    if (out_state != nullptr) {
        *out_state = state;
    }
    return 0;
}

int32_t GttsBridge::thread_result(uint32_t thread, HValue* out_result) {
    GttsValue value{};
    GttsError err{};
    const int32_t rc = gtts_vm_thread_get_result(vm_, thread, &value, &err);
    if (rc != 0) {
        return fail_with(err);
    }
    if (out_result != nullptr && arena_ != nullptr) {
        *out_result = arena_->from_gtts(value);
    }
    return 0;
}

bool GttsBridge::thread_is_alive(uint32_t thread) {
    int32_t alive = 0;
    GttsError err{};
    if (gtts_vm_thread_is_alive(vm_, thread, &alive, &err) != 0) {
        return false;
    }
    return alive != 0;
}

int32_t GttsBridge::thread_error(uint32_t thread, GttsError* out_error) {
    GttsError err{};
    const int32_t rc = gtts_vm_thread_get_error(vm_, thread, &err);
    if (out_error != nullptr) {
        *out_error = err;
    }
    if (rc == 1) {
        last_error_ = err;
        return 1;
    }
    return rc;
}

int32_t GttsBridge::resume_thread(uint32_t thread) {
    GttsError err{};
    const int32_t rc = gtts_vm_thread_resume(vm_, thread, &err);
    return rc == 0 ? 0 : fail_with(err);
}

int32_t GttsBridge::notify_boundary(uint32_t thread) {
    GttsError err{};
    const int32_t rc = gtts_vm_thread_notify_boundary(vm_, thread, &err);
    return rc == 0 ? 0 : fail_with(err);
}

int32_t GttsBridge::call_method(uint32_t thread_id, HObject* receiver, const char* name, int argc,
                                const HValue* argv, HValue* out_value) {
    if (!validate_args(argc, argv)) {
        return -1;
    }
    if (vm_ == nullptr || arena_ == nullptr || receiver == nullptr) {
        return -1;
    }
    HValue recv_hv{};
    recv_hv.tag = HV_OBJECT;
    recv_hv.object = receiver;
    std::string recv_scratch;
    GttsValue recv = arena_->to_gtts(recv_hv, recv_scratch);
    std::vector<GttsValue> args;
    std::vector<std::string> scratches;
    convert_args(argv, argc, *arena_, args, scratches);
    GttsValue value{};
    GttsError err{};
    const int32_t rc = gtts_vm_call_method(vm_, thread_id, &recv, name,
                                           args.empty() ? 0u : static_cast<uint32_t>(argc),
                                           args.empty() ? nullptr : args.data(), &value, &err);
    if (rc != 0) {
        return fail_with(err);
    }
    if (out_value != nullptr) {
        *out_value = arena_->from_gtts(value);
    }
    return 0;
}

int32_t GttsBridge::call_function(uint32_t thread_id, GttsModuleId module, const char* name, int argc,
                                  const HValue* argv, HValue* out_value) {
    if (!validate_args(argc, argv)) {
        return -1;
    }
    if (vm_ == nullptr || arena_ == nullptr) {
        return -1;
    }
    std::vector<GttsValue> args;
    std::vector<std::string> scratches;
    convert_args(argv, argc, *arena_, args, scratches);
    GttsValue value{};
    GttsError err{};
    const int32_t rc = gtts_vm_call_function(vm_, thread_id, module, name,
                                             args.empty() ? 0u : static_cast<uint32_t>(argc),
                                             args.empty() ? nullptr : args.data(), &value, &err);
    if (rc != 0) {
        return fail_with(err);
    }
    if (out_value != nullptr) {
        *out_value = arena_->from_gtts(value);
    }
    return 0;
}

int32_t GttsBridge::call_frame(uint32_t thread_id, GttsModuleId module, const char* entry,
                               HObject* receiver_or_null, int argc, const HValue* argv,
                               HValue* out_value) {
    if (!validate_args(argc, argv)) {
        return -1;
    }
    if (vm_ == nullptr || arena_ == nullptr) {
        return -1;
    }
    std::vector<GttsValue> args;
    std::vector<std::string> scratches;
    convert_args(argv, argc, *arena_, args, scratches);
    GttsValue receiver_value{};
    GttsValue* receiver_ptr = nullptr;
    if (receiver_or_null != nullptr) {
        HValue hv{};
        hv.tag = HV_OBJECT;
        hv.object = receiver_or_null;
        std::string scratch;
        receiver_value = arena_->to_gtts(hv, scratch);
        receiver_ptr = &receiver_value;
    }
    GttsValue value{};
    GttsError err{};
    const int32_t rc = gtts_vm_call_frame(vm_, thread_id, module, entry, receiver_ptr,
                                          args.empty() ? 0u : static_cast<uint32_t>(argc),
                                          args.empty() ? nullptr : args.data(), &value, &err);
    if (rc != 0) {
        return fail_with(err);
    }
    if (out_value != nullptr) {
        *out_value = arena_->from_gtts(value);
    }
    return 0;
}

HValue GttsBridge::make_nil() {
    return HValue{};
}

HValue GttsBridge::make_bool(bool value) {
    HValue out{};
    out.tag = HV_BOOL;
    out.bits = value ? 1 : 0;
    return out;
}

HValue GttsBridge::make_int(int32_t value) {
    HValue out{};
    out.tag = HV_INT;
    out.bits = static_cast<uint32_t>(value);
    return out;
}

HValue GttsBridge::make_double(double value) {
    HValue out{};
    out.tag = HV_DOUBLE;
    std::memcpy(&out.bits, &value, sizeof(value));
    return out;
}

HValue GttsBridge::make_string(const char* utf8, uint32_t len) {
    HValue out{};
    if (vm_ == nullptr || arena_ == nullptr || utf8 == nullptr) {
        fail_bad_arg("null string data");
        return out;
    }
    GttsValue c{};
    GttsError err{};
    if (gtts_vm_value_new_string(vm_, utf8, len, &c, &err) != 0) {
        fail_with(err);
        return out;
    }
    return arena_->from_gtts(c);
}

HValue GttsBridge::make_symbol(const std::string& text) {
    HValue out{};
    if (vm_ == nullptr || arena_ == nullptr) {
        return out;
    }
    GttsValue c{};
    GttsError err{};
    if (gtts_vm_value_new_symbol(vm_, text.data(), static_cast<uint32_t>(text.size()), &c, &err) != 0) {
        fail_with(err);
        return out;
    }
    return arena_->from_gtts(c);
}

HValue GttsBridge::new_array() {
    GttsValue c{};
    GttsError err{};
    if (gtts_vm_new_array(vm_, &c, &err) != 0) {
        fail_with(err);
        return HValue{};
    }
    return arena_->from_gtts(c);
}

HValue GttsBridge::new_map() {
    GttsValue c{};
    GttsError err{};
    if (gtts_vm_new_map(vm_, &c, &err) != 0) {
        fail_with(err);
        return HValue{};
    }
    return arena_->from_gtts(c);
}

HValue GttsBridge::new_object(const char* class_name) {
    GttsValue c{};
    GttsError err{};
    if (gtts_vm_new_object(vm_, class_name, &c, &err) != 0) {
        fail_with(err);
        return HValue{};
    }
    return arena_->from_gtts(c);
}

HValue GttsBridge::new_scope(const char* name) {
    GttsValue c{};
    GttsError err{};
    if (gtts_vm_new_scope(vm_, name, &c, &err) != 0) {
        fail_with(err);
        return HValue{};
    }
    return arena_->from_gtts(c);
}

HValue GttsBridge::array_get(HObject* object, uint32_t index) {
    return arena_ != nullptr ? arena_->array_get(object, index) : HValue{};
}

int32_t GttsBridge::array_push(HObject* object, const HValue& value) {
    return arena_ != nullptr ? arena_->array_push(object, value) : -1;
}

HValue GttsBridge::map_get(HObject* object, const HValue& key, bool* found) {
    HValue out{};
    const bool ok = arena_ != nullptr ? arena_->map_get(object, key, &out) : false;
    if (found != nullptr) {
        *found = ok;
    }
    return out;
}

int32_t GttsBridge::map_insert(HObject* object, const HValue& key, const HValue& value) {
    return arena_ != nullptr ? arena_->map_insert(object, key, value) : -1;
}

bool GttsBridge::get_attr(HObject* object, const char* name, HValue* out) {
    return arena_ != nullptr ? arena_->get_attr(object, name, out) : false;
}

int32_t GttsBridge::set_attr(HObject* object, const char* name, const HValue& value) {
    return arena_ != nullptr ? arena_->set_attr(object, name, value) : -1;
}

std::string GttsBridge::object_graph(const HValue& root) {
    if (vm_ == nullptr || arena_ == nullptr) {
        return {};
    }
    std::string scratch;
    GttsValue c = arena_->to_gtts(root, scratch);
    uint32_t len = 0;
    GttsError err{};
    if (gtts_vm_object_graph(vm_, &c, 1, nullptr, 0, &len, &err) != 0) {
        fail_with(err);
        return {};
    }
    std::vector<char> buffer(static_cast<size_t>(len) + 1, 0);
    if (gtts_vm_object_graph(vm_, &c, 1, buffer.data(), static_cast<uint32_t>(buffer.size()), &len, &err) != 0) {
        fail_with(err);
        return {};
    }
    return std::string(buffer.data(), len);
}

bool GttsBridge::value_to_string(const HValue& value, std::string* out) {
    if (vm_ == nullptr || arena_ == nullptr || out == nullptr) {
        return false;
    }
    std::string scratch;
    GttsValue c = arena_->to_gtts(value, scratch);
    uint32_t len = 0;
    GttsError err{};
    if (gtts_vm_value_to_string(vm_, &c, nullptr, 0, &len, &err) != 0) {
        fail_with(err);
        return false;
    }
    std::vector<char> buffer(static_cast<size_t>(len) + 1, 0);
    if (gtts_vm_value_to_string(vm_, &c, buffer.data(), static_cast<uint32_t>(buffer.size()), &len, &err) != 0) {
        fail_with(err);
        return false;
    }
    out->assign(buffer.data(), len);
    return true;
}

bool GttsBridge::value_equal(const HValue& a, const HValue& b, bool* out_equal) {
    if (vm_ == nullptr || arena_ == nullptr || out_equal == nullptr) {
        return false;
    }
    std::string scratch_a;
    std::string scratch_b;
    GttsValue ca = arena_->to_gtts(a, scratch_a);
    GttsValue cb = arena_->to_gtts(b, scratch_b);
    int32_t equal = 0;
    GttsError err{};
    if (gtts_vm_value_equal(vm_, &ca, &cb, &equal, &err) != 0) {
        fail_with(err);
        return false;
    }
    *out_equal = equal != 0;
    return true;
}

bool GttsBridge::register_native(const char* name, GttsNativeId id, NativeFn fn) {
    if (name == nullptr || fn == nullptr) {
        return false;
    }
    const std::string name_str(name);
    auto existing_name = natives_by_name_.find(name_str);
    if (existing_name != natives_by_name_.end() && existing_name->second.id != id) {
        return false;
    }
    auto existing_id = natives_by_id_.find(id);
    if (existing_id != natives_by_id_.end() && existing_id->second.name != name_str) {
        return false;
    }
    NativeEntry entry{};
    entry.id = id;
    entry.fn = fn;
    entry.curated = false;
    entry.name = name_str;
    natives_by_name_[name_str] = entry;
    natives_by_id_[id] = entry;
    return true;
}

bool GttsBridge::register_curated_native(const char* name, GttsNativeId id) {
    if (vm_ == nullptr || name == nullptr) {
        return false;
    }
    GttsNativeSpec spec{};
    spec.abi_version = GTTS_VM_ABI_VERSION_NUMBER;
    spec.name = name;
    spec.native_id = id;
    spec.argc = -1;
    spec.flags = 0;
    GttsError err{};
    if (gtts_vm_validate_native_spec(&spec, &err) != 0) {
        fail_with(err);
        return false;
    }
    if (gtts_vm_register_curated_native(vm_, &spec, &err) != 0) {
        fail_with(err);
        return false;
    }
    return true;
}

int32_t GttsBridge::invoke_native_direct(uint32_t thread_id, GttsNativeId id, const char* name,
                                         int argc, const HValue* argv, HValue* out_value) {
    if (vm_ == nullptr || arena_ == nullptr) {
        return -1;
    }
    std::vector<GttsValue> args;
    std::vector<std::string> scratches;
    convert_args(argv, argc, *arena_, args, scratches);
    GttsValue value{};
    GttsError err{};
    const int32_t rc = gtts_vm_invoke_native(
        vm_, thread_id, id, name, args.empty() ? 0u : static_cast<uint32_t>(argc),
        args.empty() ? nullptr : args.data(), &value, &err);
    if (rc != 0) {
        return fail_with(err);
    }
    if (out_value != nullptr) {
        *out_value = arena_->from_gtts(value);
    }
    return 0;
}

size_t GttsBridge::native_call_count() const {
    return vm_ != nullptr ? static_cast<size_t>(gtts_vm_native_call_count(vm_)) : 0;
}

uint64_t GttsBridge::instruction_count() const {
    return vm_ != nullptr ? gtts_vm_instruction_count(vm_) : 0;
}

}  // namespace gtts_adhoc
