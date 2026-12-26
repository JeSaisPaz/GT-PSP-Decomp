import { showMessage } from "gtts:ui";

export function run(): GttsExampleResult {
  const shown = showMessage("Saved", "Progress saved to profile.");
  if (!shown.ok) {
    return { ok: false, code: shown.code, message: "showMessage failed" };
  }

  const bad = showMessage("Saved", "");
  if (!bad.ok) {
    if (bad.code !== "invalid_message") {
      return { ok: false, code: bad.code, message: "expected invalid_message" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_message", message: "empty message body must fail" };
}
