import { clearHudText, setHudText } from "gtts:ui";

export function run(): GttsExampleResult {
  const set = setHudText("gear", "3");
  if (!set.ok) {
    return { ok: false, code: set.code, message: "setHudText failed" };
  }
  const cleared = clearHudText("gear");
  if (!cleared.ok) {
    return { ok: false, code: cleared.code, message: "clearHudText failed" };
  }

  const bad = clearHudText("missing_slot");
  if (!bad.ok) {
    if (bad.code !== "unknown_hud") {
      return { ok: false, code: bad.code, message: "expected unknown_hud" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_hud", message: "clearing an unset HUD slot must fail" };
}
