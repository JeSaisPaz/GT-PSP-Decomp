import { setTimeLimit } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const good = setTimeLimit(120);
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "setTimeLimit failed: " + good.code };
  }
  const bad = setTimeLimit(-1);
  if (!bad.ok) {
    if (bad.code !== "invalid_time_limit") {
      return { ok: false, code: "assertion_failed", message: "expected invalid_time_limit, got " + bad.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "negative time limit must fail" };
}
