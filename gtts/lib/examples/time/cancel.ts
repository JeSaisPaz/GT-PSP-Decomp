import { after, cancel } from "gtts:time";

export function run(): GttsExampleResult {
  const timer = after(60000, () => {});
  if (!timer.ok) {
    return { ok: false, code: timer.code, message: timer.message };
  }
  const ended = cancel(timer.value);
  if (!ended.ok) {
    return { ok: false, code: ended.code, message: ended.message };
  }

  const again = cancel(timer.value);
  if (!again.ok && again.code !== "unknown_timer") {
    return { ok: false, code: again.code, message: "expected unknown_timer" };
  }
  return { ok: true, value: null };
}
