import { confirm } from "gtts:ui";

export function run(): GttsExampleResult {
  const opened = confirm("Quit", "Return to the main menu?", "Yes", "No");
  if (!opened.ok) {
    return { ok: false, code: opened.code, message: "confirm failed" };
  }
  if (opened.value === "") {
    return { ok: false, code: "unknown_dialog", message: "confirm must return a dialog id" };
  }

  const bad = confirm("", "Body", "Yes", "No");
  if (!bad.ok) {
    if (bad.code !== "invalid_message") {
      return { ok: false, code: bad.code, message: "expected invalid_message" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_message", message: "empty dialog title must fail" };
}
