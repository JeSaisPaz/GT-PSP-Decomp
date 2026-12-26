import { snapshot } from "gtts:devtools";

export function run(): GttsExampleResult {
  const snap = snapshot();
  if (!snap.ok) {
    return { ok: false, code: "state_unavailable", message: "snapshot unavailable: " + snap.code };
  }
  if (snap.value.failures !== 0) {
    return { ok: false, code: "state_unavailable", message: "fresh session must have no failures" };
  }
  if (snap.value.logs < 0 || snap.value.marks < 0) {
    return { ok: false, code: "state_unavailable", message: "counters must be non-negative" };
  }
  return { ok: true, value: null };
}
