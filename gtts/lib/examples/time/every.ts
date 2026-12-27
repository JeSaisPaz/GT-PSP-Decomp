import { cancel, every } from "gtts:time";
import { log } from "gtts:devtools";

let rounds: int = 0;

export function run(): GttsExampleResult {
  const timer = every(1000, (payload) => {
    rounds = rounds + 1;
    log("second " + rounds);
    if (rounds == 10) {
      cancel(payload.timerId);
    }
  });
  if (!timer.ok) {
    return { ok: false, code: timer.code, message: timer.message };
  }

  const bad = every(0, () => {});
  if (!bad.ok && bad.code !== "invalid_value") {
    return { ok: false, code: bad.code, message: "expected invalid_value" };
  }
  return { ok: true, value: null };
}
