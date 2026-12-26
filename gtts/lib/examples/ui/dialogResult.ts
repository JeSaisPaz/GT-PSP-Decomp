import { confirm, dialogResult } from "gtts:ui";

export function run(): GttsExampleResult {
  const opened = confirm("Quit", "Return to the main menu?", "Yes", "No");
  if (!opened.ok) {
    return { ok: false, code: opened.code, message: "confirm failed" };
  }
  const state = dialogResult(opened.value);
  if (!state.ok) {
    return { ok: false, code: state.code, message: "dialogResult failed" };
  }
  if (state.value.status !== "pending") {
    return { ok: false, code: "unknown_dialog", message: "new dialog must be pending" };
  }

  const bad = dialogResult("missing_dialog");
  if (!bad.ok) {
    if (bad.code !== "unknown_dialog") {
      return { ok: false, code: bad.code, message: "expected unknown_dialog" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_dialog", message: "unknown dialog must fail" };
}
