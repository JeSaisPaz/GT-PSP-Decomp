import { setHudText } from "gtts:ui";

export function run(): GttsExampleResult {
  const set = setHudText("lap_time", "00:00.000");
  if (!set.ok) {
    return { ok: false, code: set.code, message: "setHudText failed" };
  }
  if (set.value !== null) {
    return { ok: false, code: "invalid_message", message: "setHudText must return nil on success" };
  }

  const bad = setHudText("", "text");
  if (!bad.ok) {
    if (bad.code !== "invalid_id") {
      return { ok: false, code: bad.code, message: "expected invalid_id" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_id", message: "empty HUD slot id must fail" };
}
