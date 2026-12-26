import { setLapLimit } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const good = setLapLimit(3);
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "setLapLimit failed: " + good.code };
  }
  const bad = setLapLimit(0);
  if (!bad.ok) {
    if (bad.code !== "invalid_laps") {
      return { ok: false, code: "assertion_failed", message: "expected invalid_laps, got " + bad.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "zero laps must fail" };
}
