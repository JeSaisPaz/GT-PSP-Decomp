#include "pc_natives_native.hpp"

#include "gt_native_fn.h"
#include "core/core.hpp"
#include "mod/api/gtts_host.hpp"
#include "mod/api/race_physics.hpp"
#include "mod/api/race_scene.hpp"
#include "mod/car_models.hpp"
#include "native/race_hooks.h"
#include "mod/menu_mouse.hpp"
#include "mod/save_store.hpp"
#include "mod/tables/garage_park.hpp"
#include "mod/tables/maker_names.hpp"
#include "mod/track_scenery.hpp"
#include "mod/track_records.hpp"
#include "mod/tables/courses.hpp"
#include "mod/pc_natives.hpp"
#include "native_host.hpp"
#include "mod/menu_pages.hpp"
#include "vfs/vol.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// Host addresses are the natives' code pointers: native code calls them as they are, recompiled code
// through RecompBridge::add_host_native. Called as (result holder, argc, argv).
extern "C" void gt_pc_native_get(std::uint32_t out, std::uint32_t argc, std::uint32_t argv);
extern "C" void gt_pc_native_set(std::uint32_t out, std::uint32_t argc, std::uint32_t argv);
extern "C" void gt_pc_native_list(std::uint32_t out, std::uint32_t argc, std::uint32_t argv);
extern "C" void gt_pc_native_capture(std::uint32_t out, std::uint32_t argc, std::uint32_t argv);
extern "C" void gt_pc_native_capture_state(std::uint32_t out, std::uint32_t argc, std::uint32_t argv);
extern "C" void gt_pc_native_text(std::uint32_t out, std::uint32_t argc, std::uint32_t argv);
extern "C" void gt_pc_native_host(std::uint32_t out, std::uint32_t argc, std::uint32_t argv);
#if GT_NATIVE_LINKED_GAME
extern "C" std::uint32_t gt_script_mods_off[2]; // rewrite/adhoc/script_guard.inc
#endif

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
        code_address(&gt_pc_native_capture_state), code_address(&gt_pc_native_text),
        code_address(&gt_pc_native_host)};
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
    gt::mod::add_maker_names(engine);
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

namespace {
// The record boards of mods' tracks: the host answers the game's getBoard/insert natives. Guest memory is
// the process's own (NativeEngine); game functions are reached through the guest->native table.
class NativeRecordGuest final : public gt::mod::RecordGuest {
public:
    std::uint32_t read32(std::uint32_t addr) override {
        std::uint32_t v = 0;
        if (addr != 0) std::memcpy(&v, reinterpret_cast<const void *>(static_cast<std::uintptr_t>(addr)), 4);
        return v;
    }
    void write32(std::uint32_t addr, std::uint32_t value) override {
        if (addr != 0) std::memcpy(reinterpret_cast<void *>(static_cast<std::uintptr_t>(addr)), &value, 4);
    }
    void read(std::uint32_t addr, void *out, std::size_t n) override {
        if (addr != 0 && n != 0) std::memcpy(out, reinterpret_cast<const void *>(static_cast<std::uintptr_t>(addr)), n);
    }
    void write(std::uint32_t addr, const void *in, std::size_t n) override {
        if (addr != 0 && n != 0) std::memcpy(reinterpret_cast<void *>(static_cast<std::uintptr_t>(addr)), in, n);
    }
    std::uint32_t alloc(std::uint32_t size) override {
        return static_cast<std::uint32_t>(call_va(0x0035e344u, size, 0, 0, 0, 0, 0));
    }
    std::uint64_t call_va(std::uint32_t va, std::uint64_t a0, std::uint64_t a1, std::uint64_t a2, std::uint64_t a3,
                          std::uint64_t a4, std::uint64_t a5) override {
        const void *fn = gt_native_fn_for_guest(gt::pc::kImageBase + va);
        if (fn == nullptr) return 0;
        using Fn = std::uint64_t(GT_GUEST_ABI *)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t,
                                                 std::uint64_t, std::uint64_t);
        return reinterpret_cast<Fn>(const_cast<void *>(fn))(a0, a1, a2, a3, a4, a5);
    }
    std::uint64_t call_ptr(std::uint32_t ptr, std::uint64_t a0, std::uint64_t a1, std::uint64_t a2) override {
        if (ptr == 0) return 0;
        const void *fn = reinterpret_cast<const void *>(static_cast<std::uintptr_t>(ptr));
        if (ptr >= 0x08800000u && ptr < 0x09000000u)
            if (const void *table = gt_native_fn_for_guest(ptr)) fn = table;
        using Fn = std::uint64_t(GT_GUEST_ABI *)(std::uint64_t, std::uint64_t, std::uint64_t);
        return reinterpret_cast<Fn>(const_cast<void *>(fn))(a0, a1, a2);
    }
};

std::string outside_name_of(const gt::mod::tables::Course &course, bool reverse) {
    if (!reverse) return course.id;
    const std::size_t colon = course.id.find(':');
    return colon == std::string::npos ? course.id : course.id.substr(0, colon + 1) + "r_" + course.id.substr(colon + 1);
}

bool lookup_mod_course(void *, std::uint32_t row, std::string &outside, std::string &road_key) {
    for (const auto &course : gt::mod::tables::courses()) {
        if (course.id.find(':') == std::string::npos) continue;
        if (course.row == row) {
            outside = outside_name_of(course, false);
            road_key = course.road_key;
            return true;
        }
        if (course.reverse && course.reverse_row != 0 && course.reverse_row == row) {
            outside = outside_name_of(course, true);
            road_key = course.road_key;
            return true;
        }
    }
    return false;
}

void record_hook_impl(std::uint32_t which, std::uint32_t object, std::uint32_t self, std::int32_t argc,
                      std::uint32_t argv, std::uint32_t fake_fn, std::uint32_t fake_value) {
    auto &records = gt::mod::track_records();
    if (!records.usable()) {
        const auto &dir = gt::save::mod_store().dir();
        if (!dir.empty()) records.open(dir);
    }
    NativeRecordGuest guest;
    gt::mod::record_hook(which, object, self, argc, argv, fake_fn, fake_value, guest, &lookup_mod_course, nullptr);
}

} // namespace

extern "C" GT_GUEST_ABI void record_hook_bridge(std::uint32_t which, std::uint32_t object, std::uint32_t self,
                                                std::int32_t argc, std::uint32_t argv, std::uint32_t fake_fn,
                                                std::uint32_t fake_value)
{
    gt::native::record_hook_impl(which, object, self, argc, argv, fake_fn, fake_value);
}

#if GT_NATIVE_LINKED_GAME
extern "C" GT_GUEST_ABI void gt_native_record_hook(std::uint32_t which, std::uint32_t object, std::uint32_t self,
                                                   std::int32_t argc, std::uint32_t argv, std::uint32_t fake_fn,
                                                   std::uint32_t fake_value)
{
    gt::native::record_hook_impl(which, object, self, argc, argv, fake_fn, fake_value);
}
#endif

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
    return !g_fog_recompiled && g_fog_scale && !gt::mod::race::own_fog() ? g_fog_scale() : 1.0f;
}

void pc_race_pad(std::uint32_t state)
{
    pc::apply_pedals(reinterpret_cast<std::uint8_t *>(static_cast<std::uintptr_t>(state)), gt::core::g_pad_accel,
                     gt::core::g_pad_brake);
}

void pc_menu_input(std::uint32_t device)
{
    NativeEngine engine;
    gt::mod::MenuPages &pages = gt::mod::menu_pages();
    pages.tick(engine, device);
    pc::g_menu_mouse.tick(engine, device);
    pc::g_menu_mouse.turns(&pages.turns);
}

std::uint32_t volume_file(const char *name, std::uint32_t *file)
{
    const gt::vfs::VolEntry *found = gt::core::g_vfs.volume_aside(name);
    if (found == nullptr) return 0;
    file[0] = static_cast<std::uint32_t>(found->offset / 0x40u);
    file[1] = static_cast<std::uint32_t>(found->csize);
    file[2] = found->compressed ? 1u : 0u;
    file[3] = static_cast<std::uint32_t>(found->usize);
    return 1;
}

namespace {

// Runs a script file of the volume in the game's root module.
void load_script(pc::Engine &e, std::string_view path)
{
    constexpr std::uint32_t kSystem = pc::kImageBase + 0x299d14u, kRootModule = pc::kImageBase + 0x297cb0u,
                            kAppend = pc::kImageBase + 0x3ead1cu, kLoad = pc::kImageBase + 0x2780f8u,
                            kRelease = pc::kImageBase + 0x2579ecu,
                            kEmptyText = pc::kImageBase + 0x570fd0u + 12u; // the text behind its header
    const std::uint32_t held = e.scratch(8), text = held + 4u, bytes = e.scratch(path.size());
    e.write(bytes, path.data(), path.size());
    e.write(text, &kEmptyText, 4);
    e.call(kAppend, text, bytes, static_cast<std::uint32_t>(path.size()));
    e.call(kSystem, held);
    e.call(kLoad, e.load32(e.call(kRootModule, e.load32(held))), text);
    e.call(kRelease, held);
}

} // namespace

// L or R on the main menu while nothing of ours is in the game yet: it is now, and the key goes on to its handler.
void menu_key(void *widget, std::uint32_t context, std::uint32_t event)
{
    gt::mod::MenuPages &pages = gt::mod::menu_pages();
    if (!pages.asleep()) return;
    NativeEngine engine;
    const std::uint32_t key = engine.load32(event + 0x28u);
    if ((key != 65500u && key != 65495u) ||
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(widget)) != gt::mod::MenuPages::main_menu(engine, context))
        return;
    pages.wake();
    gt::core::g_clock_stands = true;  // the player sees no pause
    load_script(engine, "/scripts/gtmod/wake");
    gt::core::g_clock_stands = false;
}

void script_fault(const char *source, std::uint32_t line, const char *words, const char *name)
{
    pc::script_fault(source, line, words, name);
}

std::uint32_t script_memory() { return gt::core::user_mem_free_bytes(true); }

void script_number(char *text, std::uint32_t size, double value, std::uint32_t single)
{
    const double magnitude = std::fabs(value);
    if (!std::isfinite(value) || value == 0) {
        std::snprintf(text, size, "%s", std::isnan(value) ? "NaN" : value == 0 ? "0" : value > 0 ? "Infinity" : "-Infinity");
        return;
    }
    // Very large and very small ones with an exponent, the others with as few places as give them back.
    const bool exponent = magnitude >= 1e21 || magnitude < 1e-7;
    for (int digits = exponent; digits < 24; ++digits) {
        std::snprintf(text, size, exponent ? "%.*g" : "%.*f", digits, value);
        const double back = std::strtod(text, nullptr);
        if (single != 0u ? static_cast<float>(back) == static_cast<float>(value) : back == value) return;
    }
}

std::uint32_t race_hook(std::uint32_t point, std::uint32_t a, std::uint32_t b, std::uint32_t c)
{
    if (point >= GT_CAR_LOADED && point <= GT_CAR_END) return gt::mod::car_hook(point, a, b, c);
    if (point == GT_TRACK_FILES || point == GT_TRACK_GONE) return gt::mod::track_hook(point, a, b);
    return gt::mod::race::hook(point, a, b, c);
}

// The copy of mods' cars beside the save belongs to the career in memory: read with it, or written from it.
bool g_garage_copy_known = false;

// A copy that could not be put back (its career was changed by a build that drops such cars, or another career was
// begun) is not lost to the next one: it goes to garage.old1 and on, to be brought back by hand.
void keep_garage_copy(gt::save::SaveStore &store)
{
    const std::string *copy = store.get("@cars", "garage");
    if (std::exchange(g_garage_copy_known, true) || copy == nullptr) return;
    const std::string kept = *copy;
    for (int n = 1; n <= 9; ++n) {
        const std::string key = "garage.old" + std::to_string(n);
        const std::string *old = store.get("@cars", key);
        if (old != nullptr && *old == kept) return;
        if (old != nullptr && n < 9) continue;
        const bool done = store.set("@cars", key, kept);
        std::fprintf(stderr, "[mods] garage: the saved cars of mods do not fit this career; %s %s\n",
                     done ? "their copy is kept as" : "there is no room to keep them as", key.c_str());
        return;
    }
}

std::uint32_t garage_call(std::uint32_t op, const void *collection, const void *in, std::uint32_t in_size,
                          const void *vacant, void *out)
{
    const auto *bytes = static_cast<const std::uint8_t *>(in);
    // The part of the save that mods' cars are in is also kept beside it, for when a build that does not know it
    // has saved over it (mod/tables/garage_park.hpp). Only the collection's own save and load have a store to use.
    auto &store = gt::save::mod_store();
    std::vector<std::uint8_t> restored;
    if (op == 0) g_garage_copy_known = !gt::mod::garage_copy({bytes, in_size}).empty();
    if (op == 0 && store.usable())
        if (const std::string *copy = store.get("@cars", "garage"); copy && copy->size() > 2)
            if (gt::mod::garage_restore({bytes, in_size}, copy->substr(1, copy->size() - 2), &restored)) {
                bytes = restored.data();
                in_size = static_cast<std::uint32_t>(restored.size());
                g_garage_copy_known = true;
            }
    const std::uint32_t size = gt::mod::garage_hook(op, collection, bytes, in_size,
                                                    static_cast<const std::uint8_t *>(vacant),
                                                    static_cast<std::uint8_t *>(out));
    if (op == 1 && out != nullptr && size != 0 && store.usable()) {
        keep_garage_copy(store);
        const std::string copy = gt::mod::garage_copy({static_cast<const std::uint8_t *>(out), size});
        if (copy.empty())
            store.erase("@cars", "garage");
        else
            store.set("@cars", "garage", '"' + copy + '"');
    }
    return size;
}

void use_image_natives(void (*const *fns)(std::uint32_t, std::uint32_t, std::uint32_t)) { g_image_natives = fns; }

void install_pc_natives(pc::Host &host, RecompBridge *recomp, std::function<float()> fog_scale)
{
    g_host = &host;
    g_fog_scale = std::move(fog_scale);
    gt::mod::register_host_functions();
#if GT_NATIVE_LINKED_GAME
    gt::mod::host_off_bits(gt_script_mods_off);
#endif
    if (recomp == nullptr) return;
    g_fog_recompiled = recomp->runs_recompiled(pc::kImageBase + pc::kCourseFog);
    for (auto *fn : {&gt_pc_native_get, &gt_pc_native_set, &gt_pc_native_list, &gt_pc_native_capture,
                     &gt_pc_native_capture_state, &gt_pc_native_text, &gt_pc_native_host})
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
GT_PC_NATIVE(gt_pc_native_host, Host)
#undef GT_PC_NATIVE

#if GT_NATIVE_LINKED_GAME
extern "C" void gt_native_script_fault(const char *source, std::uint32_t line, const char *words, const char *name)
{
    gt::native::script_fault(source, line, words, name);
}

extern "C" void gt_native_script_number(char *text, std::uint32_t size, double value, std::uint32_t single)
{
    gt::native::script_number(text, size, value, single);
}

extern "C" std::uint32_t gt_native_script_memory() { return gt::native::script_memory(); }

extern "C" std::uint32_t gt_native_race_hook(std::uint32_t point, std::uint32_t a, std::uint32_t b, std::uint32_t c)
{
    return gt::native::race_hook(point, a, b, c);
}

extern "C" std::uint32_t gt_native_volume_file(const char *name, std::uint32_t *file)
{
    return gt::native::volume_file(name, file);
}

extern "C" void gt_native_menu_key(void *widget, std::uint32_t context, std::uint32_t event)
{
    gt::native::menu_key(widget, context, event);
}

extern "C" std::uint32_t gt_native_garage(std::uint32_t op, const void *collection, const void *in,
                                          std::uint32_t in_size, const void *vacant, void *out)
{
    return gt::native::garage_call(op, collection, in, in_size, vacant, out);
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
