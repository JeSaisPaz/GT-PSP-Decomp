import { notify } from "gtts:ui";

export function run(): GttsExampleResult {
  const shown = notify("Race started");
  if (!shown.ok) {
    return { ok: false, code: shown.code, message: "notify failed" };
  }

  const bad = notify("   ");
  if (!bad.ok) {
    if (bad.code !== "invalid_message") {
      return { ok: false, code: bad.code, message: "expected invalid_message" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_message", message: "blank notification must fail" };
}
