import { setOpponents } from "gtts:gameplay";
import type { OpponentSpec } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const roster: OpponentSpec[] = [
    { carId: "civic_type_r_ek_97", aiSkill: 65, startDelayMs: 0, powerPercent: 100 },
    { carId: "integra_type_r_dc2_98", aiSkill: 70, startDelayMs: 0, powerPercent: 100 },
    { carId: "s2000_99", aiSkill: 75, startDelayMs: 0, powerPercent: 100 },
  ];
  const applied = setOpponents(roster);
  if (!applied.ok) {
    return { ok: false, code: applied.code, message: "setOpponents failed" };
  }

  const bad = setOpponents([]);
  if (!bad.ok) {
    if (bad.code !== "invalid_opponent") {
      return { ok: false, code: bad.code, message: "expected invalid_opponent" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_opponent", message: "empty opponent roster must fail" };
}
