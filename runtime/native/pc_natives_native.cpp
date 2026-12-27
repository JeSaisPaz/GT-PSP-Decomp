#include "pc_natives_native.hpp"

#include "gt_native_fn.h"
#include "core/core.hpp"
#include "mod/menu_mouse.hpp"
#include "native_host.hpp"

#include <cstdio>
#include <cstring>

// Host addresses are the natives' code pointers: native code calls them as they are, recompiled code
// through RecompBridge::add_host_native. Called as (result holder, argc, argv).
extern "C" void gt_pc_native_get(std::uint32_t out, std::uint32_t argc, std::uint32_t argv);
extern "C" void gt_pc_native_set(std::uint32_t out, std::uint32_t argc, std::uint32_t argv);
extern "C" void gt_pc_native_list(std::uint32_t out, std::uint32_t argc, std::uint32_t argv);
extern "C" void gt_pc_native_capture(std::uint32_t out, std::uint32_t argc, std::uint32_t argv);
extern "C" void gt_pc_native_capture_state(std::uint32_t out, std::uint32_t argc, std::uint32_t argv);
extern "C" void gt_pc_native_text(std::uint32_t out, std::uint32_t argc, std::uint32_t argv);

namespace gt::native {
namespace {

pc::Host *g_host = nullptr;
bool g_added = false;
std::function<float()> g_fog_scale;
// The fog setup runs recompiled: its entry is seen by recompiled_entry, whoever calls it.
bool g_fog_recompiled = false;
// With --code: the image's natives.
void (*const *g_image_natives)(std::uint32_t, std::uint32_t, std::uint32_t) = nullptr;
static_assert(pc::kNatives == GT_PC_NATIVES);

std::uint32_t code_address(void (*fn)(std::uint32_t, std::uint32_t, std::uint32_t))
{
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(fn));
}

const std::uint32_t (&natives())[pc::kNatives]
{
    static std::uint32_t fns[pc::kNatives] = {
        code_address(&gt_pc_native_get),     code_address(&gt_pc_native_set),
        code_address(&gt_pc_native_list),    code_address(&gt_pc_native_capture),
        code_address(&gt_pc_native_capture_state), code_address(&gt_pc_native_text)};
    if (g_image_natives != nullptr)
        for (int i = 0; i < pc::kNatives; ++i) fns[i] = code_address(g_image_natives[i]);
    return fns;
}

// Guest memory is the process's own; scratch comes from the guest stack, which native frames leave
// unused below guest_sp (recompiled code called next stays below it).
class NativeEngine final : public pc::Engine {
public:
    NativeEngine() : host_(HostCall::current()), saved_sp_(host_.guest_sp) { host_.guest_sp &= ~15u; }
    ~NativeEngine() override { host_.guest_sp = saved_sp_; }

    void read(std::uint32_t addr, void *out, std::size_t n) override { std::memcpy(out, at(addr), n); }
    void write(std::uint32_t addr, const void *in, std::size_t n) override { std::memcpy(at(addr), in, n); }
    std::uint32_t scratch(std::size_t n) override
    {
        return host_.guest_sp -= static_cast<std::uint32_t>((n + 15u) & ~std::size_t{15u});
    }
    std::uint32_t call(std::uint32_t code, std::uint32_t a0, std::uint32_t a1, std::uint32_t a2,
                       std::uint32_t a3, std::uint32_t t0) override
    {
        // `code` is a guest address (pc:: constants) or a host one (pointers native code stored).
        using Fn = std::uint64_t (GT_GUEST_ABI *)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
        const void *fn = gt_native_fn_for_guest(code);
        if (fn == nullptr) fn = at(code);
        return static_cast<std::uint32_t>(reinterpret_cast<Fn>(const_cast<void *>(fn))(a0, a1, a2, a3, t0));
    }

private:
    static void *at(std::uint32_t addr) { return reinterpret_cast<void *>(static_cast<std::uintptr_t>(addr)); }

    HostCall &host_;
    std::uint32_t saved_sp_;
};

void add(NativeEngine &engine, std::uint32_t module)
{
    pc::add_natives(engine, module, natives());
    std::fprintf(stderr, "[native] PC natives added\n");
}

void invoke(pc::Native which, std::uint32_t out, std::uint32_t argc, std::uint32_t argv)
{
    NativeEngine engine;
    pc::invoke(engine, *g_host, which, out, argc, argv);
}

// Every recompiled function entry. The fog setup is scaled and the pedals and the mouse join here when recompiled
// code calls it or is it; the game function that fills MSystemPatch is recompiled then too, so the call that creates
// the module never passes the wrapper below.
void recompiled_entry(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t pc)
{
    if (pc == pc::kImageBase + pc::kCourseFog && g_fog_scale) {
        const float scale = g_fog_scale();
        ctx.fpr[12] *= scale;
        ctx.fpr[13] *= scale;
        return;
    }
    if (pc == pc::kImageBase + pc::kRacePad) return pc_race_pad(ctx.gpr[6]);
    if (pc == pc::kImageBase + pc::kMenuInput) {
        HostCall &host = HostCall::current();
        const std::uint32_t saved_sp = host.guest_sp;
        host.guest_sp = ctx.gpr[29];
        pc_menu_input(ctx.gpr[4]);
        host.guest_sp = saved_sp;
        return;
    }
    if (pc != pc::kImageBase + pc::kDefineStatic) return;
    // The game defines installedPatch, one of its own statics, on the module (a0); its code pointer
    // is a guest address, or a host one when read from relocated data.
    const std::uint32_t patch = pc::kImageBase + pc::kInstalledPatch;
    const void *native = gt_native_fn_for_guest(patch);
    if (ctx.gpr[6] != patch && ctx.gpr[6] != static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(native)))
        return;
    HostCall &host = HostCall::current();
    const std::uint32_t saved_sp = host.guest_sp;
    host.guest_sp = ctx.gpr[29];
    {
        NativeEngine engine;
        add(engine, ctx.gpr[4]);
    }
    host.guest_sp = saved_sp;
    g_added = true;
}

} // namespace

void pc_native_call(std::uint32_t which, std::uint32_t out, std::uint32_t argc, std::uint32_t argv)
{
    if (g_host != nullptr && which < static_cast<std::uint32_t>(pc::kNatives))
        invoke(static_cast<pc::Native>(which), out, argc, argv);
}

// MSystemPatch is complete: it gets the natives, unless recompiled code added them on the way.
void pc_module_created(std::uint32_t module)
{
    if (g_host != nullptr && !g_added) {
        NativeEngine engine;
        add(engine, module);
    }
    g_added = false;
}

// 1 leaves the fog as the game set it; recompiled fog is scaled at its entry instead.
float pc_fog_scale()
{
    return !g_fog_recompiled && g_fog_scale ? g_fog_scale() : 1.0f;
}

void pc_race_pad(std::uint32_t state)
{
    pc::apply_pedals(reinterpret_cast<std::uint8_t *>(static_cast<std::uintptr_t>(state)), gt::core::g_pad_accel,
                     gt::core::g_pad_brake);
}

void pc_menu_input(std::uint32_t device)
{
    NativeEngine engine;
    pc::g_menu_mouse.tick(engine, device);
}

void script_fault(const char *source, std::uint32_t line, const char *words, const char *name)
{
    pc::script_fault(source, line, words, name);
}

void use_image_natives(void (*const *fns)(std::uint32_t, std::uint32_t, std::uint32_t)) { g_image_natives = fns; }

void install_pc_natives(pc::Host &host, RecompBridge *recomp, std::function<float()> fog_scale)
{
    g_host = &host;
    g_fog_scale = std::move(fog_scale);
    if (recomp == nullptr) return;
    g_fog_recompiled = recomp->runs_recompiled(pc::kImageBase + pc::kCourseFog);
    for (auto *fn : {&gt_pc_native_get, &gt_pc_native_set, &gt_pc_native_list, &gt_pc_native_capture,
                     &gt_pc_native_capture_state, &gt_pc_native_text})
        recomp->add_host_native(fn);
    recomp->set_entry_listener(&recompiled_entry);
}

} // namespace gt::native

#define GT_PC_NATIVE(name, which)                                                                \
    extern "C" void name(std::uint32_t out, std::uint32_t argc, std::uint32_t argv)              \
    {                                                                                            \
        gt::native::invoke(gt::pc::Native::which, out, argc, argv);                              \
    }
GT_PC_NATIVE(gt_pc_native_get, Get)
GT_PC_NATIVE(gt_pc_native_set, Set)
GT_PC_NATIVE(gt_pc_native_list, List)
GT_PC_NATIVE(gt_pc_native_capture, Capture)
GT_PC_NATIVE(gt_pc_native_capture_state, CaptureState)
GT_PC_NATIVE(gt_pc_native_text, Text)
#undef GT_PC_NATIVE

#if GT_NATIVE_LINKED_GAME
extern "C" void gt_native_script_fault(const char *source, std::uint32_t line, const char *words, const char *name)
{
    gt::native::script_fault(source, line, words, name);
}

// --wrap=fn_str_existpatch_002230ac (CMakeLists.txt): pc::kModuleSetup, which creates MSystemPatch.
extern "C" std::int32_t *__real_fn_str_existpatch_002230ac(std::int32_t *object);
extern "C" std::int32_t *__wrap_fn_str_existpatch_002230ac(std::int32_t *object)
{
    std::int32_t *result = __real_fn_str_existpatch_002230ac(object);
    gt::native::pc_module_created(static_cast<std::uint32_t>(*object));
    return result;
}

// --wrap=FUN_0010a3a4 (CMakeLists.txt): pc::kCourseFog, the course's fog setup.
extern "C" void gen_b04_course_r2_00_0010a3a4(float near, float far, float fvalue3, std::uint32_t value4);
extern "C" void __wrap_FUN_0010a3a4(float near, float far, float fvalue3, std::uint32_t value4)
{
    const float scale = gt::native::pc_fog_scale();
    gen_b04_course_r2_00_0010a3a4(near * scale, far * scale, fvalue3, value4);
}

// --wrap=FUN_001277e8 (CMakeLists.txt): pc::kRacePad, the race reads its pad.
extern "C" void gen_b04_course_03_001277e8(std::uint32_t *object, void *out, void *state);
extern "C" void __wrap_FUN_001277e8(std::uint32_t *object, void *out, void *state)
{
    gt::native::pc_race_pad(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(state)));
    gen_b04_course_03_001277e8(object, out, state);
}

// --wrap=FUN_00179118 (CMakeLists.txt): pc::kMenuInput, the menus read the pad.
extern "C" void gen_p2r2_b05_00_00179118(void *device);
extern "C" void __wrap_FUN_00179118(void *device)
{
    gt::native::pc_menu_input(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(device)));
    gen_p2r2_b05_00_00179118(device);
}
#endif
