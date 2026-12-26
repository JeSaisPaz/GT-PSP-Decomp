import { log } from "gtts:devtools";
import type { LogLevel } from "gtts:devtools";

export function run(): GttsExampleResult {
  const emitted = log("info", "race setup loaded");
  if (!emitted.ok) {
    return { ok: false, code: emitted.code, message: "log failed" };
  }

  const badLevel = ("ver" + "bose") as LogLevel;
  const bad = log(badLevel, "message");
  if (!bad.ok) {
    if (bad.code !== "invalid_level") {
      return { ok: false, code: bad.code, message: "expected invalid_level" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_level", message: "unknown log level must fail" };
}
