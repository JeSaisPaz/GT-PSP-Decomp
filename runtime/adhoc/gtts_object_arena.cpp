// Target-ABI object nodes and vtable trampolines for the GTTS VM bridge.
//
// Each VM object token has exactly one HObject node for the arena lifetime.
// Vtable trampolines call back into gtts-vm-ffi object operations so a native
// that retains argv[0] and later mutates it through the node sees/commits the
// same VM object.

#include "adhoc/gtts_bridge.hpp"

#include <atomic>
#include <cstring>
#include <memory>
#include <string>

namespace gtts_adhoc {

namespace {

constexpr size_t kGuestNodeStride = 64;
constexpr size_t kGuestArenaBytes = 64 * 1024;

std::atomic<size_t> g_live_string_bytes{0};
std::atomic<size_t> g_live_string_count{0};

std::shared_ptr<const std::string> make_owned_string(std::string bytes) {
    const size_t size = bytes.size();
    auto* node = new std::string(std::move(bytes));
    g_live_string_bytes.fetch_add(size, std::memory_order_relaxed);
    g_live_string_count.fetch_add(1, std::memory_order_relaxed);
    return std::shared_ptr<const std::string>(node, [size](const std::string* owned) {
        g_live_string_bytes.fetch_sub(size, std::memory_order_relaxed);
        g_live_string_count.fetch_sub(1, std::memory_order_relaxed);
        delete owned;
    });
}

}  // namespace

GttsObjectArena::GttsObjectArena(GttsObjectBackend backend, GttsVm* vm)
    : backend_(backend), vm_(vm) {
    if (backend_ == GttsObjectBackend::RecompiledGuest32) {
        // Stable guest slab: node guest pointers must not move when more nodes
        // are materialized.
        guest_arena_.assign(kGuestArenaBytes, 0);
    }
}

GttsObjectArena::~GttsObjectArena() = default;

size_t GttsObjectArena::owned_string_bytes() const {
    return g_live_string_bytes.load(std::memory_order_relaxed);
}

size_t GttsObjectArena::owned_string_count() const {
    return g_live_string_count.load(std::memory_order_relaxed);
}

HObject* GttsObjectArena::allocate_node(uint64_t token, uint32_t kind) {
    auto node = std::make_unique<HObject>();
    node->arena = this;
    node->token = token;
    node->kind = kind;
    node->refcount = 1;
    node->vtbl = node_vtable();
    node->value.tag = HV_OBJECT;
    node->value.object = node.get();
    if (backend_ == GttsObjectBackend::RecompiledGuest32) {
        const size_t count = nodes_.size();
        const size_t offset = count * kGuestNodeStride;
        if (offset + kGuestNodeStride <= guest_arena_.size()) {
            node->guest_offset = static_cast<uint32_t>(offset);
            node->guest_node = guest_arena_.data() + offset;
        }
    }
    HObject* raw = node.get();
    nodes_.emplace(token, std::move(node));
    return raw;
}

HObject* GttsObjectArena::node_for_token(uint64_t token) {
    if (token == 0 || vm_ == nullptr) {
        return nullptr;
    }
    auto it = nodes_.find(token);
    if (it != nodes_.end()) {
        return it->second.get();
    }
    uint32_t kind = 0;
    GttsError err{};
    gtts_vm_object_kind(vm_, token, &kind, &err);
    return allocate_node(token, kind);
}

HObject* GttsObjectArena::make_scalar_node(const HValue& value) {
    constexpr size_t kMaxActiveScalarNodes = 65'536;
    if (scalar_slots_.size() - scalar_free_.size() >= kMaxActiveScalarNodes) {
        return nullptr;
    }
    size_t index = 0;
    if (!scalar_free_.empty()) {
        index = scalar_free_.back();
        scalar_free_.pop_back();
    } else {
        index = scalar_slots_.size();
        scalar_slots_.emplace_back();
        scalar_slot_index_[&scalar_slots_.back().node] = index;
    }
    HObject& node = scalar_slots_[index].node;
    node = HObject{};
    node.value = value;
    node.value.object = nullptr;
    node.vtbl = node_vtable();
    node.arena = this;
    node.token = 0;
    node.kind = 0;
    node.refcount = 1;
    node.guest_node = nullptr;
    node.guest_offset = 0;
    return &node;
}

void GttsObjectArena::release_scalar_nodes(const std::vector<HObject*>& nodes) {
    for (HObject* node : nodes) {
        if (node == nullptr) {
            continue;
        }
        auto it = scalar_slot_index_.find(node);
        if (it == scalar_slot_index_.end()) {
            continue;
        }
        const size_t index = it->second;
        HObject& slot_node = scalar_slots_[index].node;
        if (slot_node.arena == nullptr) {
            continue;  // already released
        }
        slot_node = HObject{};
        scalar_free_.push_back(index);
    }
}

HValue GttsObjectArena::from_gtts_borrowed(const GttsValue& value) {
    HValue out{};
    out.tag = static_cast<uint32_t>(value.tag);
    out.flags = value.flags;
    out.bits = value.bits;
    out.string_ptr = value.string_ptr;
    out.string_len = value.string_len;
    if (value.tag == GTTS_VALUE_OBJECT) {
        out.object = node_for_token(value.object);
    }
    return out;
}

HValue GttsObjectArena::from_gtts(const GttsValue& value) {
    HValue out = from_gtts_borrowed(value);
    if (value.tag == GTTS_VALUE_STRING || value.tag == GTTS_VALUE_SYMBOL ||
        value.tag == GTTS_VALUE_VOID || value.tag == GTTS_VALUE_EXCEPTION) {
        if (value.string_ptr != nullptr && value.string_len > 0) {
            out.string_owner = make_owned_string(std::string(value.string_ptr, value.string_len));
            out.string_ptr = out.string_owner->data();
            out.string_len = static_cast<uint32_t>(out.string_owner->size());
        } else if (value.string_len == 0) {
            out.string_ptr = "";
            out.string_len = 0;
        }
    }
    return out;
}

GttsValue GttsObjectArena::to_gtts(const HValue& value, std::string& scratch) {
    GttsValue out{};
    out.tag = static_cast<int32_t>(value.tag);
    out.flags = value.flags;
    out.bits = value.bits;
    out.string_len = value.string_len;
    switch (value.tag) {
        case HV_OBJECT:
            out.object = value.object != nullptr ? value.object->token : value.bits;
            break;
        case HV_STRING:
        case HV_SYMBOL:
        case HV_EXCEPTION:
        case HV_VOID:
            if (value.string_ptr != nullptr && value.string_len > 0) {
                scratch.assign(value.string_ptr, value.string_len);
                out.string_ptr = scratch.data();
                out.string_len = static_cast<uint32_t>(scratch.size());
            }
            break;
        default:
            break;
    }
    return out;
}

int GttsObjectArena::array_count(HObject* object, uint32_t* out_count) {
    if (object == nullptr || out_count == nullptr) {
        return -1;
    }
    GttsError err{};
    return gtts_vm_object_array_count(vm_, object->token, out_count, &err);
}

HValue GttsObjectArena::array_get(HObject* object, uint32_t index) {
    HValue out{};
    if (object == nullptr) {
        return out;
    }
    GttsError err{};
    GttsValue value{};
    if (gtts_vm_object_array_get(vm_, object->token, index, &value, &err) != 0) {
        return out;
    }
    return from_gtts(value);
}

int GttsObjectArena::array_set(HObject* object, uint32_t index, const HValue& value) {
    if (object == nullptr) {
        return -1;
    }
    std::string scratch;
    GttsValue c = to_gtts(value, scratch);
    GttsError err{};
    return gtts_vm_object_array_set(vm_, object->token, index, &c, &err);
}

int GttsObjectArena::array_push(HObject* object, const HValue& value) {
    if (object == nullptr) {
        return -1;
    }
    std::string scratch;
    GttsValue c = to_gtts(value, scratch);
    GttsError err{};
    return gtts_vm_object_array_push(vm_, object->token, &c, &err);
}

int GttsObjectArena::map_insert(HObject* object, const HValue& key, const HValue& value) {
    if (object == nullptr) {
        return -1;
    }
    std::string key_scratch;
    std::string val_scratch;
    GttsValue ck = to_gtts(key, key_scratch);
    GttsValue cv = to_gtts(value, val_scratch);
    GttsError err{};
    return gtts_vm_object_map_insert(vm_, object->token, &ck, &cv, &err);
}

bool GttsObjectArena::map_get(HObject* object, const HValue& key, HValue* out) {
    if (object == nullptr || out == nullptr) {
        return false;
    }
    std::string scratch;
    GttsValue ck = to_gtts(key, scratch);
    GttsValue cv{};
    int found = 0;
    GttsError err{};
    if (gtts_vm_object_map_get(vm_, object->token, &ck, &cv, &found, &err) != 0) {
        return false;
    }
    if (found != 0) {
        *out = from_gtts(cv);
    }
    return found != 0;
}

bool GttsObjectArena::get_attr(HObject* object, const char* name, HValue* out) {
    if (object == nullptr || out == nullptr || name == nullptr) {
        return false;
    }
    GttsValue cv{};
    int found = 0;
    GttsError err{};
    if (gtts_vm_object_get_attr(vm_, object->token, name, &cv, &found, &err) != 0) {
        return false;
    }
    if (found != 0) {
        *out = from_gtts(cv);
    }
    return found != 0;
}

int GttsObjectArena::set_attr(HObject* object, const char* name, const HValue& value) {
    if (object == nullptr || name == nullptr) {
        return -1;
    }
    std::string scratch;
    GttsValue cv = to_gtts(value, scratch);
    GttsError err{};
    return gtts_vm_object_set_attr(vm_, object->token, name, &cv, &err);
}

namespace {

uint32_t tramp_kind(HObject* node) {
    return node != nullptr ? node->kind : 0;
}

int tramp_array_count(HObject* node, uint32_t* out) {
    return node != nullptr && node->arena != nullptr ? node->arena->array_count(node, out) : -1;
}

int tramp_array_get(HObject* node, uint32_t index, HValue* out) {
    if (node == nullptr || node->arena == nullptr || out == nullptr) {
        return -1;
    }
    *out = node->arena->array_get(node, index);
    return 0;
}

int tramp_array_set(HObject* node, uint32_t index, const HValue* value) {
    return node != nullptr && node->arena != nullptr && value != nullptr
               ? node->arena->array_set(node, index, *value)
               : -1;
}

int tramp_array_push(HObject* node, const HValue* value) {
    return node != nullptr && node->arena != nullptr && value != nullptr
               ? node->arena->array_push(node, *value)
               : -1;
}

int tramp_map_count(HObject* node, uint32_t* out) {
    if (node == nullptr || out == nullptr || node->arena == nullptr) {
        return -1;
    }
    GttsError err{};
    return gtts_vm_object_map_count(node->arena->vm(), node->token, out, &err);
}

int tramp_map_get(HObject* node, const HValue* key, HValue* out, int* found) {
    if (node == nullptr || node->arena == nullptr || key == nullptr || out == nullptr) {
        return -1;
    }
    const bool ok = node->arena->map_get(node, *key, out);
    if (found != nullptr) {
        *found = ok ? 1 : 0;
    }
    return 0;
}

int tramp_map_insert(HObject* node, const HValue* key, const HValue* value) {
    return node != nullptr && node->arena != nullptr && key != nullptr && value != nullptr
               ? node->arena->map_insert(node, *key, *value)
               : -1;
}

int tramp_get_attr(HObject* node, const char* name, HValue* out, int* found) {
    if (node == nullptr || node->arena == nullptr || out == nullptr) {
        return -1;
    }
    const bool ok = node->arena->get_attr(node, name, out);
    if (found != nullptr) {
        *found = ok ? 1 : 0;
    }
    return 0;
}

int tramp_set_attr(HObject* node, const char* name, const HValue* value) {
    return node != nullptr && node->arena != nullptr && name != nullptr && value != nullptr
               ? node->arena->set_attr(node, name, *value)
               : -1;
}

const GttsNodeVTable kNodeVTable = {
    tramp_kind,      tramp_array_count, tramp_array_get,  tramp_array_set, tramp_array_push,
    tramp_map_count, tramp_map_get,     tramp_map_insert, tramp_get_attr,  tramp_set_attr,
};

}  // namespace

const GttsNodeVTable* GttsObjectArena::node_vtable() const {
    return &kNodeVTable;
}

}  // namespace gtts_adhoc
