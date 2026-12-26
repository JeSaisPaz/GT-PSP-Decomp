#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "mod/raw_hooks.hpp"

using namespace gt::mod;
static int g_failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); ++g_failures; } } while (0)

static RawFunctionInfo fn_info(uint32_t addr, std::string name, uint32_t size = 16,
                               std::string source = "rewrite/test.c") {
  RawFunctionInfo i;
  i.addr = addr; i.size = size; i.name = std::move(name); i.source = std::move(source);
  i.signature.ret = RawArgType::Int;
  i.signature.args = {RawArgType::Int, RawArgType::GuestPtr};
  i.hookable = size > 0 && !i.source.empty();
  return i;
}

int main() {
  // Registry load + name/alias/address/rename-map resolution.
  RawHookRegistry reg;
  std::string err;
  CHECK(reg.load_file(std::string(GT_REPO_ROOT) + "/registry/functions.json", &err));
  if (!err.empty()) std::fprintf(stderr, "registry load: %s\n", err.c_str());
  CHECK(reg.size() == 30377);
  const RawFunctionInfo* f0 = reg.resolve("0x00000028");
  CHECK(f0 != nullptr && f0->addr == 0x28 && f0->name == "FUN_00000028");
  CHECK(f0 && f0->aliases.size() == 1 && f0->aliases[0] == "fn_str_gt5m_np_passp_caller");
  CHECK(reg.resolve("fn_str_gt5m_np_passp_caller") == f0);  // readable rename map alias
  CHECK(reg.resolve("FUN_00000028") == f0);
  CHECK(f0 && f0->signature.ret == RawArgType::Void && f0->signature.args.empty());
  const RawFunctionInfo* f1 = reg.resolve("0x00132748");
  CHECK(f1 != nullptr && f1->signature.ret == RawArgType::GuestPtr && f1->signature.args.size() == 3);
  CHECK(reg.resolve("no_such_function") == nullptr);
  // Inlined code (no size/source or explicit hookable=false) is rejected.
  RawFunctionInfo inlined = fn_info(0x08810000, "inlined_helper", 0, "");
  CHECK(!reg.is_hookable(inlined));
  reg.add(inlined);
  inlined.hookable = false; inlined.size = 8; inlined.source = "rewrite/x.c";
  CHECK(!reg.is_hookable(inlined));
  RawFunctionInfo jump = fn_info(0x08810040, "jump_table_target", 24, "tool/jump-table");
  reg.add(jump);
  CHECK(reg.resolve("jump_table_target") != nullptr && reg.resolve("0x08810040") != nullptr);

  // Typed GuestPtr reads/writes with bounds checks.
  RawGuestArena arena(0x08900000u, 64, 0);
  uint32_t a = 0x12345678u, b = 0;
  GuestPtr<uint32_t> p(&arena, 0x08900004u);
  CHECK(p.valid());
  CHECK(p.write(a));
  uint32_t got = 0;
  CHECK(p.read(&got) && got == a);
  CHECK(!GuestPtr<uint32_t>(&arena, 0x08900040u).read(&got));  // out of bounds
  CHECK(!GuestPtr<uint32_t>(&arena, 0x088ffffcu).write(b));
  GuestPtr<uint16_t> p16 = p.cast<uint16_t>();
  uint16_t low = 0;
  CHECK(p16.read(&low) && low == 0x5678u);
  CHECK(p16.offset<uint16_t>(2).read(&low) && low == 0x1234u);

  RawHookDispatcher disp(&reg);
  disp.set_memory(&arena);
  CHECK(disp.register_hook_name("missing_fn", RawHookMode::Before, "m", true, [](RawHookContext&, RawCall&) {}).code == "unknown_function");
  CHECK(disp.register_hook_name("inlined_helper", RawHookMode::Before, "m", true, [](RawHookContext&, RawCall&) {}).code == "not_hookable");
  CHECK(disp.register_hook_name("0x00000028", RawHookMode::Before, "m", false, [](RawHookContext&, RawCall&) {}).code == "unsafe_required");
  ProfileRawHook bad_mode; bad_mode.function = "0x00000028"; bad_mode.mode = "sideways"; bad_mode.script = "s"; bad_mode.export_name = "e";
  CHECK(disp.register_hook(bad_mode, "m", true, [](RawHookContext&, RawCall&) {}).code == "invalid_mode");

  const uint32_t addr = 0x08810040u;  // jump-table target entry
  int before_calls = 0, after_calls = 0, replace_calls = 0, orig_calls = 0;
  std::vector<std::string> order;
  auto reg_before = disp.register_hook_name("jump_table_target", RawHookMode::Before, "m", true,
      [&](RawHookContext& ctx, RawCall& call) {
        CHECK(ctx.mode == RawHookMode::Before && ctx.function == addr);
        ++before_calls; order.push_back("before");
        CHECK(!call.args.empty() && call.args[0].kind == RawArgType::Int);
        call.args[0] = RawValue::make_int(call.args[0].i + 1);
        // Typed guest pointer access from the handler.
        GuestPtr<uint32_t> ptr(ctx.memory, 0x08900004u);
        uint32_t v = 0;
        CHECK(ptr.read(&v) && v == 0x12345678u);
      });
  CHECK(reg_before.ok);
  auto reg_after = disp.register_hook_name("jump_table_target", RawHookMode::After, "m", true,
      [&](RawHookContext& ctx, RawCall& call) {
        CHECK(ctx.mode == RawHookMode::After);
        ++after_calls; order.push_back("after");
        CHECK(call.has_ret && call.ret.kind == RawArgType::Int);
        call.ret = RawValue::make_int(call.ret.i * 2);
      });
  CHECK(reg_after.ok);
  auto reg_replace = disp.register_hook_name("jump_table_target", RawHookMode::Replace, "m", true,
      [&](RawHookContext& ctx, RawCall& call) {
        CHECK(ctx.mode == RawHookMode::Replace);
        ++replace_calls; order.push_back("replace");
        RawHookError e;
        if (!ctx.call_orig(call, &e)) ctx.fail(e.code, e.message);
        if (!ctx.failed) {
          call.ret = RawValue::make_int(call.ret.i + 100);
          call.has_ret = true;
        }
      });
  CHECK(reg_replace.ok);
  RawCall call;
  call.args = {RawValue::make_int(5), RawValue::make_ptr(0x08900004u)};
  auto original = [&](RawCall& c, RawHookError*) {
    ++orig_calls;
    // Original sees modified arg (6); returns arg+1 = 7.
    c.ret = RawValue::make_int(c.args[0].i + 1);
    c.has_ret = true;
    return true;
  };
  RawHookError herr;
  CHECK(disp.invoke_name("0x08810040", &call, original, &herr));
  CHECK(before_calls == 1 && replace_calls == 1 && orig_calls == 1 && after_calls == 1);
  CHECK((order == std::vector<std::string>{"before", "replace", "after"}));
  // before: 5 -> 6; orig returns 7; replace adds 100 -> 107; after doubles -> 214.
  CHECK(call.has_ret && call.ret.i == 214);
  call.args[0] = RawValue::make_int(5);
  CHECK(disp.invoke_name("jump_table_target", &call, original, &herr));
  CHECK(call.ret.i == 214 && orig_calls == 2);

  // A replace hook that does not call orig replaces the function entirely.
  {
    RawHookDispatcher d2(&reg);
    CHECK(d2.register_hook_name("jump_table_target", RawHookMode::Replace, "m", true,
        [](RawHookContext& ctx, RawCall& c) { c.ret = RawValue::make_int(999); c.has_ret = true; (void)ctx; }).ok);
    int oc = 0;
    RawCall c; c.args = {RawValue::make_int(1)};
    CHECK(d2.invoke(addr, &c, [&](RawCall&, RawHookError*) { ++oc; return true; }));
    CHECK(oc == 0 && c.has_ret && c.ret.i == 999);
  }

  // Reentrant/recursive replace calls original recursively through the dispatcher.
  {
    RawHookRegistry rr;
    rr.add(fn_info(0x08820000, "recursive_fn"));
    RawHookDispatcher rd(&rr);
    int depth_calls = 0, replace_entries = 0;
    CHECK(rd.register_hook_name("recursive_fn", RawHookMode::Replace, "m", true,
        [&](RawHookContext& ctx, RawCall& c) {
          ++replace_entries;
          RawHookError e;
          if (!ctx.call_orig(c, &e)) ctx.fail(e.code, e.message);
        }).ok);
    std::function<bool(RawCall&, RawHookError*)> orig;
    orig = [&](RawCall& c, RawHookError*) {
      ++depth_calls;
      int n = c.args.empty() ? 0 : c.args[0].i;
      if (n <= 0) { c.ret = RawValue::make_int(0); c.has_ret = true; return true; }
      RawCall inner;
      inner.args = {RawValue::make_int(n - 1)};
      if (!rd.invoke(0x08820000, &inner, orig, nullptr)) return false;
      c.ret = RawValue::make_int(inner.ret.i + 1);
      c.has_ret = true;
      return true;
    };
    RawCall c; c.args = {RawValue::make_int(5)};
    CHECK(rd.invoke(0x08820000, &c, orig));
    CHECK(c.ret.i == 5 && depth_calls == 6 && replace_entries == 6);
  }

  // Error reporting in one hook does not stop others.
  {
    RawHookRegistry rr; rr.add(fn_info(0x08830000, "err_fn"));
    RawHookDispatcher rd(&rr);
    int second = 0;
    CHECK(rd.register_hook_name("err_fn", RawHookMode::Before, "a", true,
        [](RawHookContext& ctx, RawCall&) { ctx.fail("hook_failed", "bad"); }).ok);
    CHECK(rd.register_hook_name("err_fn", RawHookMode::Before, "b", true,
        [&](RawHookContext&, RawCall&) { ++second; }).ok);
    RawCall c;
    CHECK(rd.invoke(0x08830000, &c, [](RawCall&, RawHookError*) { return true; }));
    CHECK(second == 1 && rd.errors().size() == 1 && rd.errors()[0].code == "hook_failed");
  }

  // Disabled path: vanilla trace/result, no hooks touched.
  {
    RawHookRegistry rr; rr.add(fn_info(0x08840000, "disabled_fn"));
    RawHookDispatcher rd(&rr);
    int hook_calls = 0;
    CHECK(rd.register_hook_name("disabled_fn", RawHookMode::Before, "m", true,
        [&](RawHookContext&, RawCall&) { ++hook_calls; }).ok);
    rd.set_enabled(false);
    int original_calls = 0;
    RawCall c;
    auto orig = [&](RawCall& call, RawHookError*) { ++original_calls; call.ret = RawValue::make_int(7); call.has_ret = true; return true; };
    CHECK(rd.invoke(0x08840000, &c, orig));
    CHECK(hook_calls == 0 && original_calls == 1 && c.ret.i == 7 && rd.errors().empty());
    rd.set_enabled(true);
    c = RawCall{};
    CHECK(rd.invoke(0x08840000, &c, orig));
    CHECK(hook_calls == 1 && original_calls == 2);
  }

  // Unsafe raw hook parsing in Profile comes from resolved manifest; accept only
  // registered unsafe mod hooks (badge enforced by gtcore resolver separately).
  if (g_failures) {
    std::fprintf(stderr, "raw_hooks_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("raw_hooks_tests: ok\n");
  return 0;
}
