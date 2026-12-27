import { opponents, setOpponents } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const applied = setOpponents([{ carId: "s2000_99", aiSkill: 80 }]);
  if (!applied.ok) {
    return { ok: false, code: applied.code, message: applied.message };
  }
  const waiting = opponents();
  if (!waiting.ok) {
    return { ok: false, code: waiting.code, message: waiting.message };
  }
  if (waiting.value.length !== 1 || waiting.value[0].carId !== "s2000_99") {
    return { ok: false, code: "assertion_failed", message: "unexpected opponents" };
  }
  return { ok: true, value: null };
}
