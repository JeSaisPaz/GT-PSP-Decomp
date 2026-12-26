import { definePage, focused, setFocus, showPage } from "gtts:ui";

export function run(): GttsExampleResult {
  const defined = definePage({ id: "help_page", title: "Help", lines: ["Line one"] });
  if (!defined.ok) {
    return { ok: false, code: defined.code, message: "definePage failed" };
  }
  const shown = showPage("help_page");
  if (!shown.ok) {
    return { ok: false, code: shown.code, message: "showPage failed" };
  }
  const initial = focused("help_page");
  if (!initial.ok) {
    return { ok: false, code: initial.code, message: "focused failed" };
  }
  if (initial.value !== null) {
    return { ok: false, code: "unknown_target", message: "fresh page must have no focus target" };
  }
  const set = setFocus("help_page", "line:0");
  if (!set.ok) {
    return { ok: false, code: set.code, message: "setFocus failed" };
  }
  const current = focused("help_page");
  if (!current.ok || current.value !== "line:0") {
    return { ok: false, code: "unknown_target", message: "focus target was not recorded" };
  }

  const bad = focused("missing_container");
  if (!bad.ok) {
    if (bad.code !== "unknown_container") {
      return { ok: false, code: bad.code, message: "expected unknown_container" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_container", message: "unknown container must fail" };
}
