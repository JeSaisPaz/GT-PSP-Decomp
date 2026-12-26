import { telemetry } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const current = telemetry();
  if (!current.ok) {
    if (current.code !== "unavailable") {
      return { ok: false, code: "assertion_failed", message: "unexpected error: " + current.code };
    }
    return { ok: true, value: null };
  }
  if (current.value.speedKph < 0) return { ok: false, code: "assertion_failed", message: "speed must be non-negative" };
  if (current.value.lap < 1) return { ok: false, code: "assertion_failed", message: "lap must be 1-based" };
  if (current.value.position < 1 || current.value.position > current.value.fieldSize) {
    return { ok: false, code: "assertion_failed", message: "position out of field" };
  }
  if (current.value.totalLaps < current.value.lap) return { ok: false, code: "assertion_failed", message: "lap exceeds totalLaps" };
  return { ok: true, value: null };
}
