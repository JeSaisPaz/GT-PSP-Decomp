import { assists, setAssists } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const applied = setAssists({ abs: true, tcs: false, asm: false, steeringAssist: false });
  if (!applied.ok) {
    if (applied.code !== "unavailable") {
      return { ok: false, code: "assertion_failed", message: "unexpected error: " + applied.code };
    }
    return { ok: true, value: null };
  }
  const current = assists();
  if (!current.ok) return { ok: false, code: "assertion_failed", message: "assists read failed: " + current.code };
  if (current.value.abs !== true || current.value.tcs !== false || current.value.asm !== false || current.value.steeringAssist !== false) {
    return { ok: false, code: "assertion_failed", message: "assist settings did not round-trip" };
  }
  return { ok: true, value: null };
}
