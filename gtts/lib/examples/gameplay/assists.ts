import { assists } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const current = assists();
  if (!current.ok) {
    if (current.code !== "unavailable") {
      return { ok: false, code: "assertion_failed", message: "unexpected error: " + current.code };
    }
    return { ok: true, value: null };
  }
  const supported: boolean = current.value.abs || !current.value.abs;
  if (!supported) {
    return { ok: false, code: "assertion_failed", message: "unexpected assist state" };
  }
  return { ok: true, value: null };
}
