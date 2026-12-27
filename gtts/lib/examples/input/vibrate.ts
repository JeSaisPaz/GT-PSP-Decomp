import { on } from "gtts:events";
import { vibrate } from "gtts:input";

export function run(): GttsExampleResult {
  on("race_go", () => {
    vibrate(0.6, 250);
  });

  const bad = vibrate(2.0, 100);
  if (!bad.ok && bad.code !== "invalid_value") {
    return { ok: false, code: bad.code, message: "expected invalid_value" };
  }
  return { ok: true, value: null };
}
