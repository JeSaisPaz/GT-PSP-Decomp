import { mark } from "gtts:devtools";

export function run(): GttsExampleResult {
  const recorded = mark("frame_start");
  if (!recorded.ok) {
    return { ok: false, code: recorded.code, message: "mark failed" };
  }

  const bad = mark("   ");
  if (!bad.ok) {
    if (bad.code !== "invalid_message") {
      return { ok: false, code: bad.code, message: "expected invalid_message" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_message", message: "blank mark label must fail" };
}
