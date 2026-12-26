import { definePage, showPage } from "gtts:ui";

export function run(): GttsExampleResult {
  const defined = definePage({ id: "tip_page", title: "Tip", lines: ["Use the brakes before the apex."] });
  if (!defined.ok) {
    return { ok: false, code: defined.code, message: "definePage failed" };
  }
  const shown = showPage("tip_page");
  if (!shown.ok) {
    return { ok: false, code: shown.code, message: "showPage failed" };
  }

  const bad = showPage("missing_page");
  if (!bad.ok) {
    if (bad.code !== "unknown_page") {
      return { ok: false, code: bad.code, message: "expected unknown_page" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_page", message: "showing an undefined page must fail" };
}
