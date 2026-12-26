import { setAiDifficulty } from "gtts:gameplay";
import type { Difficulty } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const good = setAiDifficulty("hard");
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "setAiDifficulty failed: " + good.code };
  }
  const bad = setAiDifficulty("insane" as Difficulty);
  if (!bad.ok) {
    if (bad.code !== "invalid_difficulty") {
      return { ok: false, code: "assertion_failed", message: "expected invalid_difficulty, got " + bad.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "invalid difficulty must fail" };
}
