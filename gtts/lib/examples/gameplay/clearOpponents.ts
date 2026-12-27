import { clearOpponents, opponents, setOpponents } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const applied = setOpponents([{ carId: "viper_gts_99", aiSkill: 75 }]);
  if (!applied.ok) {
    return { ok: false, code: applied.code, message: applied.message };
  }
  const cleared = clearOpponents();
  if (!cleared.ok) {
    return { ok: false, code: cleared.code, message: cleared.message };
  }
  const waiting = opponents();
  if (!waiting.ok || waiting.value.length !== 0) {
    return { ok: false, code: "assertion_failed", message: "no opponent should be left" };
  }
  return { ok: true, value: null };
}
