import { setAssists } from "gtts:gameplay";

export function run(): GttsExampleResult {
  // Strong traction control for one race; everything else as the player set it.
  const applied = setAssists({ tcs: 8 });
  if (!applied.ok) {
    return { ok: false, code: applied.code, message: applied.message };
  }
  const bad = setAssists({ tcs: 11 });
  if (bad.ok || bad.code !== "invalid_assists") {
    return { ok: false, code: "assertion_failed", message: "traction control goes up to 10" };
  }
  return { ok: true, value: null };
}
