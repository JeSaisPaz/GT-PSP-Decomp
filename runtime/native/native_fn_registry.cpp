// Registry behind gt_native_fn.h: forward map (guest VA -> native) and reverse map.
#include "gt_native_fn.h"

#include <algorithm>
#include <cstdint>
#include <unordered_map>
#include <vector>

namespace {
struct Native {
    const void *fn;
    const char *sig;
};
std::unordered_map<std::uint32_t, Native> &forward()
{
    static std::unordered_map<std::uint32_t, Native> map;
    return map;
}
std::unordered_map<std::uintptr_t, std::uint32_t> &reverse()
{
    static std::unordered_map<std::uintptr_t, std::uint32_t> map;
    return map;
}
} // namespace

extern "C" const void *gt_native_fn_for_guest(std::uint32_t guest_va)
{
    const auto it = forward().find(guest_va);
    return it == forward().end() ? nullptr : it->second.fn;
}

extern "C" std::uint32_t gt_guest_for_native_fn(const void *native_fn)
{
    const auto it = reverse().find(reinterpret_cast<std::uintptr_t>(native_fn));
    return it == reverse().end() ? 0u : it->second;
}

extern "C" std::uint32_t gt_native_code_to_guest(std::uint32_t code)
{
    const std::uint32_t guest = gt_guest_for_native_fn(reinterpret_cast<const void *>(static_cast<std::uintptr_t>(code)));
    return guest != 0u ? guest : code;
}

extern "C" int gt_native_fn_register(const GtNativeFnEntry *entries, std::size_t count)
{
    int rc = 0;
    for (std::size_t i = 0; i < count; ++i) {
        const GtNativeFnEntry &e = entries[i];
        const auto [it, inserted] = forward().emplace(e.guest_va, Native{e.native_fn, e.sig});
        if (!inserted) {
            if (it->second.fn != e.native_fn) rc = -1;
            continue;
        }
        // An alias (two guest entries, one native body) keeps its first guest VA.
        reverse().emplace(reinterpret_cast<std::uintptr_t>(e.native_fn), e.guest_va);
    }
    return rc;
}

extern "C" std::size_t gt_native_fn_count(void)
{
    return forward().size();
}

extern "C" void gt_native_fn_for_each(void (*visit)(const GtNativeFnEntry *, void *), void *user)
{
    std::vector<GtNativeFnEntry> sorted;
    sorted.reserve(forward().size());
    for (const auto &[va, n] : forward()) sorted.push_back(GtNativeFnEntry{va, n.fn, n.sig});
    std::sort(sorted.begin(), sorted.end(),
              [](const GtNativeFnEntry &a, const GtNativeFnEntry &b) { return a.guest_va < b.guest_va; });
    for (const auto &e : sorted) visit(&e, user);
}

extern "C" void gt_native_fn_clear(void)
{
    forward().clear();
    reverse().clear();
}
