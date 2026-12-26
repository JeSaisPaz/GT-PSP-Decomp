import { clearOpponents, opponents, setOpponents } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const set = setOpponents([
    { carId: "rx7_spirit_r_02", aiSkill: 75, startDelayMs: 0, powerPercent: 100 },
  ]);
  if (!set.ok) {
    return { ok: false, code: set.code, message: "setOpponents failed" };
  }
  const cleared = clearOpponents();
  if (!cleared.ok) {
    if (cleared.code !== "unavailable") {
      return { ok: false, code: cleared.code, message: "unexpected error: " + cleared.code };
    }
    return { ok: true, value: null };
  }
  const current = opponents();
  if (!current.ok) {
    return { ok: false, code: current.code, message: "opponents failed" };
  }
  if (current.value.length !== 0) {
    return { ok: false, code: "assertion_failed", message: "roster should be empty after clearOpponents" };
  }
  return { ok: true, value: null };
}
