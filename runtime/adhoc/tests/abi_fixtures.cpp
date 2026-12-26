// Raw C ABI fixture checks: header compiles as C++ and the lifecycle, value,
// object, weak and canonical-graph operations work without the C++ wrapper.
#include <cstdint>
#include <cstring>

#include "gtts_vm.h"

extern "C" int gtts_bridge_abi_fixture_smoke() {
    if (GTTS_VM_ABI_VERSION_NUMBER != gtts_vm_abi_version_number()) {
        return 1;
    }
    GttsVmConfig config{};
    config.struct_size = static_cast<uint32_t>(sizeof(GttsVmConfig));
    config.trace_enabled = 0;
    config.trace_objects = 0;
    config.max_instructions_per_step = 0;
    GttsVm* vm = gtts_vm_create(&config, nullptr);
    if (vm == nullptr) {
        return 2;
    }
    GttsError err{};
    GttsValue array{};
    if (gtts_vm_new_array(vm, &array, &err) != 0 || array.tag != GTTS_VALUE_OBJECT || array.object == 0) {
        gtts_vm_destroy(vm);
        return 3;
    }
    GttsValue five{};
    gtts_vm_value_new_int(&five, 5);
    if (gtts_vm_object_array_push(vm, array.object, &five, &err) != 0) {
        gtts_vm_destroy(vm);
        return 4;
    }
    uint32_t count = 0;
    if (gtts_vm_object_array_count(vm, array.object, &count, &err) != 0 || count != 1) {
        gtts_vm_destroy(vm);
        return 5;
    }
    GttsValue got{};
    if (gtts_vm_object_array_get(vm, array.object, 0, &got, &err) != 0) {
        gtts_vm_destroy(vm);
        return 6;
    }
    int32_t value = 0;
    if (gtts_vm_value_to_int(vm, &got, &value, &err) != 0 || value != 5) {
        gtts_vm_destroy(vm);
        return 7;
    }
    GttsObjectId weak = 0;
    if (gtts_vm_object_weak(vm, array.object, &weak, &err) != 0 || weak == 0) {
        gtts_vm_destroy(vm);
        return 8;
    }
    GttsObjectId upgraded = 0;
    int32_t alive = 0;
    if (gtts_vm_object_upgrade(vm, weak, &upgraded, &alive, &err) != 0 || alive != 1 || upgraded != array.object) {
        gtts_vm_destroy(vm);
        return 9;
    }
    const char* text = "hello";
    GttsValue string_value{};
    if (gtts_vm_value_new_string(vm, text, 5, &string_value, &err) != 0) {
        gtts_vm_destroy(vm);
        return 10;
    }
    char buffer[32] = {};
    uint32_t length = 0;
    if (gtts_vm_value_to_string(vm, &string_value, buffer, sizeof(buffer), &length, &err) != 0 ||
        std::strcmp(buffer, "hello") != 0) {
        gtts_vm_destroy(vm);
        return 11;
    }
    uint32_t graph_len = 0;
    if (gtts_vm_object_graph(vm, &array, 1, nullptr, 0, &graph_len, &err) != 0 || graph_len == 0) {
        gtts_vm_destroy(vm);
        return 12;
    }
    char graph[128] = {};
    if (gtts_vm_object_graph(vm, &array, 1, graph, sizeof(graph), &graph_len, &err) != 0 ||
        std::strstr(graph, "array") == nullptr) {
        gtts_vm_destroy(vm);
        return 13;
    }
    gtts_vm_destroy(vm);
    return 0;
}
