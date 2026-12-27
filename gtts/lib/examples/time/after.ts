import { after } from "gtts:time";
import { notify } from "gtts:ui";

export function run(): GttsExampleResult {
  const timer = after(5000, () => {
    notify("Five seconds are over");
  });
  if (!timer.ok) {
    return { ok: false, code: timer.code, message: timer.message };
  }

  const bad = after(-1, () => {});
  if (!bad.ok && bad.code !== "invalid_value") {
    return { ok: false, code: bad.code, message: "expected invalid_value" };
  }
  return { ok: true, value: null };
}
