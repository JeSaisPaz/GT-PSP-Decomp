// G3 Adhoc VM redirect dispatch table (runtime-independent core).
#include "adhoc/gtts_redirect.hpp"

#include <algorithm>
#include <cstdio>

namespace gt::adhoc {

RedirectInstallResult install_redirect_table(RedirectTarget& target, AdhocVmMode mode) {
    RedirectInstallResult result{};
    result.mode = mode;
    if (mode == AdhocVmMode::Recompiled) {
        // Oracle is left untouched; no wrappers are installed.
        return result;
    }
    for (const auto& entry : vm_entry_points()) {
        const std::string wrapper_name = std::string("gtts_redirect_") + entry.id;
        if (target.install(entry, mode, wrapper_name)) {
            ++result.installed;
        } else {
            ++result.failed;
            result.diagnostics.push_back(std::string("failed to install redirect for ") + entry.id);
        }
    }
    return result;
}

IndirectCallResult diagnose_indirect_vm_call(AdhocVmMode mode, std::uint32_t runtime_address) {
    IndirectCallResult result{};
    if (mode == AdhocVmMode::Recompiled) {
        result.handled = true; // oracle path: no redirect diagnostics
        return result;
    }
    if (find_entry_by_runtime_address(runtime_address) != nullptr) {
        result.handled = true;
        return result;
    }
    // Non-entry addresses reached indirectly are reported as unsupported indirect VM
    // entries; the runtime must not fall back to the recompiled VM silently.
    char buf[64];
    std::snprintf(buf, sizeof(buf), "unsupported indirect VM entry 0x%08x", runtime_address);
    result.handled = false;
    result.diagnostic = std::string(buf) + " under --adhoc-vm " + adhoc_vm_mode_name(mode);
    return result;
}

}  // namespace gt::adhoc
