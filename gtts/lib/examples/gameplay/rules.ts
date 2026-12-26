import { rules } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const current = rules();
  if (!current.ok) {
    if (current.code !== "unavailable") {
      return { ok: false, code: "assertion_failed", message: "unexpected error: " + current.code };
    }
    return { ok: true, value: null };
  }
  if (current.value.lapLimit < 1 || current.value.lapLimit > 99) {
    return { ok: false, code: "assertion_failed", message: "lap limit out of range" };
  }
  if (current.value.timeLimitSeconds < 0 || current.value.timeLimitSeconds > 3600) {
    return { ok: false, code: "assertion_failed", message: "time limit out of range" };
  }
  return { ok: true, value: null };
}
