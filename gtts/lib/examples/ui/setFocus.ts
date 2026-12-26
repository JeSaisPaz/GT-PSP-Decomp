import { definePage, setFocus, showPage } from "gtts:ui";

export function run(): GttsExampleResult {
  const defined = definePage({ id: "help_page", title: "Help", lines: ["Line one", "Line two"] });
  if (!defined.ok) {
    return { ok: false, code: defined.code, message: "definePage failed" };
  }
  const shown = showPage("help_page");
  if (!shown.ok) {
    return { ok: false, code: shown.code, message: "showPage failed" };
  }
  const set = setFocus("help_page", "line:1");
  if (!set.ok) {
    return { ok: false, code: set.code, message: "setFocus failed" };
  }

  const bad = setFocus("help_page", "line:9");
  if (!bad.ok) {
    if (bad.code !== "unknown_target") {
      return { ok: false, code: bad.code, message: "expected unknown_target" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_target", message: "out-of-range page line must fail" };
}
