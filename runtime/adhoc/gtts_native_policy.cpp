#include "adhoc/gtts_native_policy.hpp"

#include <unordered_map>

namespace gtts_adhoc {

namespace {

bool is_binding_name(const std::string& name) {
    for (const auto& b : gtts::native_bindings()) {
        if (name == b.name || name == b.native_id) return true;
    }
    return false;
}

}  // namespace

bool is_gtts_binding_name(const std::string& name) { return is_binding_name(name); }

GttsNativeId gtts_binding_native_id(std::string_view native_id) {
    const auto& bindings = gtts::native_bindings();
    for (size_t i = 0; i < bindings.size(); ++i) {
        if (native_id == bindings[i].native_id) {
            return static_cast<GttsNativeId>(100000u + i);
        }
    }
    return 0;
}

std::vector<RegisteredGttsBinding> install_mod_native_policy(
    GttsBridge& bridge, const ModNativePolicy& policy, NativeFn host_fn,
    const std::vector<AllowedHostNative>& host_natives) {
    std::unordered_map<std::string, GttsNativeId> allowed;
    std::unordered_map<std::string, GttsNativeId> binding_ids;
    std::vector<RegisteredGttsBinding> registered;
    std::unordered_map<GttsNativeId, bool> used_ids;
    for (const auto& n : host_natives) {
        if (n.id != 0) used_ids[n.id] = true;
    }
    const auto& bindings = gtts::native_bindings();
    for (size_t i = 0; i < bindings.size(); ++i) {
        const auto& b = bindings[i];
        if (host_fn == nullptr) continue;
        GttsNativeId id = static_cast<GttsNativeId>(100000u + i);
        while (used_ids.count(id) != 0) ++id;
        if (!bridge.register_native(b.native_id, id, host_fn)) continue;
        used_ids[id] = true;
        binding_ids[b.native_id] = id;
        registered.push_back(RegisteredGttsBinding{b.name, id});
    }
    for (const auto& n : host_natives) {
        if (n.id != 0 && !n.name.empty() && !is_binding_name(n.name)) {
            allowed[n.name] = n.id;
        }
    }
    for (const auto& imp : policy.imports) {
        const gtts::NativeBinding* binding = nullptr;
        if (!imp.native_id.empty()) {
            binding = gtts::resolve_gtts_native_id(policy.grant, imp.native_id);
        } else if (!imp.module.empty() && !imp.name.empty()) {
            binding = gtts::resolve_gtts_native(policy.grant, imp.module, imp.name);
        }
        if (binding == nullptr) continue;
        auto bid = binding_ids.find(binding->native_id);
        if (bid == binding_ids.end()) continue;
        const GttsNativeId id = bid->second;
        allowed[binding->native_id] = id;
        allowed[binding->name] = id;
        allowed[binding->module] = id;
        if (!imp.module.empty() && !imp.name.empty()) {
            allowed[imp.module + "::" + imp.name] = id;
        }
    }
    bridge.set_native_resolver([allowed = std::move(allowed)](const std::string& name, GttsNativeId* out_id) {
        if (out_id == nullptr) return false;
        auto it = allowed.find(name);
        if (it == allowed.end()) return false;
        *out_id = it->second;
        return true;
    });
    return registered;
}

}  // namespace gtts_adhoc
