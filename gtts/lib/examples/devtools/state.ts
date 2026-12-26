import { state } from "gtts:devtools";

export function run(): GttsExampleResult {
  const frame = state("frame");
  if (!frame.ok) {
    return { ok: false, code: frame.code, message: "state(frame) failed" };
  }
  if (frame.value === "") {
    return { ok: false, code: "unknown_state_key", message: "frame state must not be empty" };
  }

  const bad = state("missing_key");
  if (!bad.ok) {
    if (bad.code !== "unknown_state_key") {
      return { ok: false, code: bad.code, message: "expected unknown_state_key" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_state_key", message: "unknown state key must fail" };
}
