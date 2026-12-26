// Per-mod gtts:* native resolution policy (V11 C1).
// One policy/GttsBridge pair is created per resolved mod profile: the
// manifest-derived gtts::ModGrant plus the module's IMPORT set. Unsafe or
// permissioned bindings are only reachable when resolve_gtts_native /
// resolve_gtts_native_id allows them and the binding was explicitly imported.
#pragma once

#include <string>
#include <utility>
#include <vector>

#include "adhoc/gtts_bridge.hpp"
#include "mod/api/gtts.hpp"

namespace gtts_adhoc {

struct ModNativeImport {
    std::string module;
    std::string name;
    std::string native_id;
};

struct ModNativePolicy {
    gtts::ModGrant grant;
    std::vector<ModNativeImport> imports;
};

// Extra host natives declared by a standalone fixture (not gtts bindings).
struct AllowedHostNative {
    std::string name;
    GttsNativeId id = 0;
};

// Build the resolver from policy.grant + policy.imports using
// gtts::resolve_gtts_native / resolve_gtts_native_id. Every gtts binding is
// registered under its native id with host_fn; the resolver only returns an id
// for names/modules/native ids explicitly imported and allowed by the grant, or
// for the explicitly listed host fixture natives.
struct RegisteredGttsBinding {
    std::string name;
    GttsNativeId id = 0;
};
std::vector<RegisteredGttsBinding> install_mod_native_policy(
    GttsBridge& bridge, const ModNativePolicy& policy, NativeFn host_fn,
    const std::vector<AllowedHostNative>& host_natives);

// True when a name is a gtts binding export or native id (so standalone
// fixtures cannot register a bypass under a gtts unsafe native name).
bool is_gtts_binding_name(const std::string& name);

// First candidate GttsNativeId assigned to a gtts binding (collision-adjusted).
GttsNativeId gtts_binding_native_id(std::string_view native_id);

}  // namespace gtts_adhoc
