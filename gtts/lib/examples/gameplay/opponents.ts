import { opponents, setOpponents } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const set = setOpponents([
    { carId: "nsx_type_r_02", aiSkill: 80, startDelayMs: 0, powerPercent: 100 },
  ]);
  if (!set.ok) {
    return { ok: false, code: set.code, message: "setOpponents failed" };
  }
  const current = opponents();
  if (!current.ok) {
    if (current.code !== "unavailable") {
      return { ok: false, code: current.code, message: "unexpected error: " + current.code };
    }
    return { ok: true, value: null };
  }
  if (current.value.length !== 1 || current.value[0].carId !== "nsx_type_r_02") {
    return { ok: false, code: "assertion_failed", message: "unexpected opponent roster" };
  }
  return { ok: true, value: null };
}
