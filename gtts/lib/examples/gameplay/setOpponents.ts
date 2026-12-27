import { setOpponents } from "gtts:gameplay";
import type { OpponentSpec } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const roster: OpponentSpec[] = [
    { carId: "s2000_99", aiSkill: 60 },
    { carId: "viper_gts_99", aiSkill: 90, startDelaySeconds: 10 },
  ];
  const applied = setOpponents(roster);
  if (!applied.ok) {
    return { ok: false, code: applied.code, message: applied.message };
  }
  const none = setOpponents([]);
  if (none.ok || none.code !== "invalid_opponent") {
    return { ok: false, code: "assertion_failed", message: "an empty roster must be refused" };
  }
  return { ok: true, value: null };
}
