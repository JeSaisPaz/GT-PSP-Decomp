import { closeDialog, confirm, dialogResult } from "gtts:ui";

export function run(): GttsExampleResult {
  const opened = confirm("Delete", "Delete this setup?", "Delete", "Keep");
  if (!opened.ok) {
    return { ok: false, code: opened.code, message: "confirm failed" };
  }
  const closed = closeDialog(opened.value);
  if (!closed.ok) {
    return { ok: false, code: closed.code, message: "closeDialog failed" };
  }
  const state = dialogResult(opened.value);
  if (!state.ok || state.value.status !== "cancelled") {
    return { ok: false, code: "unknown_dialog", message: "closing a pending dialog must cancel it" };
  }

  const bad = closeDialog("missing_dialog");
  if (!bad.ok) {
    if (bad.code !== "unknown_dialog") {
      return { ok: false, code: bad.code, message: "expected unknown_dialog" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_dialog", message: "unknown dialog must fail" };
}
