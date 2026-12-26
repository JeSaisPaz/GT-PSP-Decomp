import { racePhase } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const phase = racePhase();
  if (!phase.ok) {
    if (phase.code !== "unavailable") {
      return { ok: false, code: "assertion_failed", message: "unexpected error: " + phase.code };
    }
    return { ok: true, value: null };
  }
  if (phase.value !== "none" && phase.value !== "countdown" && phase.value !== "racing" && phase.value !== "results") {
    return { ok: false, code: "assertion_failed", message: "unknown race phase: " + phase.value };
  }
  return { ok: true, value: null };
}
