#include "mod/pc_natives_recompiled.hpp"

#include "core/core.hpp"
#include "mod/api/gtts_host.hpp"
#include "mod/menu_mouse.hpp"

#include <psprecomp/allegrex_context.hpp>

#include <stdexcept>
#include <string>

namespace gt::pc {
namespace {

constexpr std::uint32_t kReturnTrap = 0x00000008u;  // no guest code there

// Guest memory and calls, using the stack below the interrupted frame.
class RecompiledEngine final : public Engine {
 public:
  RecompiledEngine(psprecomp::Runtime& rt, const psprecomp::AllegrexContext& caller)
      : rt_(rt), caller_(caller), top_(caller.gpr[29] & ~15u) {}

  void read(std::uint32_t addr, void* out, std::size_t n) override {
    for (std::size_t i = 0; i < n; ++i)
      static_cast<std::uint8_t*>(out)[i] = rt_.memory().load8(addr + static_cast<std::uint32_t>(i));
  }
  void write(std::uint32_t addr, const void* in, std::size_t n) override {
    for (std::size_t i = 0; i < n; ++i)
      rt_.memory().store8(addr + static_cast<std::uint32_t>(i), static_cast<const std::uint8_t*>(in)[i]);
  }
  std::uint32_t scratch(std::size_t n) override { return top_ -= static_cast<std::uint32_t>((n + 15) & ~15u); }

  std::uint32_t call(std::uint32_t code, std::uint32_t a0, std::uint32_t a1, std::uint32_t a2,
                     std::uint32_t a3, std::uint32_t t0) override {
    psprecomp::AllegrexContext c = caller_;
    c.gpr[4] = a0;
    c.gpr[5] = a1;
    c.gpr[6] = a2;
    c.gpr[7] = a3;
    c.gpr[8] = t0;
    c.gpr[29] = c.gpr[30] = top_ - 0x40u;
    c.gpr[31] = kReturnTrap;
    c.pc = code;
    while (c.pc != kReturnTrap) {
      if (rt_.stopped() || !rt_.invoke_isolated_aot(c.pc, c))
        throw std::runtime_error("PC natives: the game call " + std::to_string(code) + " did not return");
    }
    return c.gpr[2];
  }

 private:
  psprecomp::Runtime& rt_;
  const psprecomp::AllegrexContext& caller_;
  std::uint32_t top_;
};

Host* g_host = nullptr;  // register_function takes plain function pointers
std::function<float()> g_fog_scale;
psprecomp::Runtime::RawHookPrologueFn g_previous = nullptr;

// A static native is called as (result holder, argc, argv); methods get `self` before argc.
template <Native which>
void native(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx) {
  RecompiledEngine engine(rt, ctx);
  invoke(engine, *g_host, which, ctx.gpr[4], ctx.gpr[5], ctx.gpr[6]);
  ctx.pc = ctx.gpr[31];
}

}  // namespace

void bind_recompiled(psprecomp::Runtime& rt, Host& host, const std::uint32_t (&fns)[kNatives]) {
  g_host = &host;
  gt::mod::register_host_functions();
  rt.register_function(fns[0], &native<Native::Get>, "pcGet");
  rt.register_function(fns[1], &native<Native::Set>, "pcSet");
  rt.register_function(fns[2], &native<Native::List>, "pcList");
  rt.register_function(fns[3], &native<Native::Capture>, "pcCapture");
  rt.register_function(fns[4], &native<Native::CaptureState>, "pcCaptureState");
  rt.register_function(fns[5], &native<Native::Text>, "pcText");
  rt.register_function(fns[6], &native<Native::Host>, "pcHost");
}

bool recompiled_entry(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx, std::uint32_t pc,
                      const std::uint32_t (&fns)[kNatives]) {
  if (pc != kImageBase + kDefineStatic || ctx.gpr[6] != kImageBase + kInstalledPatch) return false;
  RecompiledEngine engine(rt, ctx);
  add_natives(engine, ctx.gpr[4], fns);
  return true;
}

void install_pc_natives(psprecomp::Runtime& rt, Host& host, std::function<float()> fog_scale,
                        psprecomp::Runtime::RawHookPrologueFn previous) {
  bind_recompiled(rt, host, kRecompiledFns);
  g_fog_scale = std::move(fog_scale);
  g_previous = previous;
  // The hook runs on every function entry, so without a fog scale it removes itself once the
  // module is set up.
  rt.set_raw_hook_prologue([](psprecomp::Runtime& r, psprecomp::AllegrexContext& ctx, std::uint32_t pc) {
    if (pc == kImageBase + kCourseFog && g_fog_scale) {
      const float scale = g_fog_scale();
      ctx.fpr[12] *= scale;
      ctx.fpr[13] *= scale;
    }
    if (pc == kImageBase + kRacePad)
      apply_pedals(r.memory().raw_pointer(ctx.gpr[6], kRacePadSize), gt::core::g_pad_accel, gt::core::g_pad_brake);
    if (pc == kImageBase + kMenuInput) {
      RecompiledEngine engine(r, ctx);
      g_menu_mouse.tick(engine, ctx.gpr[4]);
    }
    if (recompiled_entry(r, ctx, pc, kRecompiledFns) && !g_fog_scale) r.set_raw_hook_prologue(g_previous);
    return g_previous && g_previous(r, ctx, pc);
  });
}

}  // namespace gt::pc
