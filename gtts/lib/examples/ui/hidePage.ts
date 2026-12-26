import { definePage, hidePage, showPage } from "gtts:ui";

export function run(): GttsExampleResult {
  const defined = definePage({ id: "tip_page", title: "Tip", lines: ["Brake before the apex."] });
  if (!defined.ok) {
    return { ok: false, code: defined.code, message: "definePage failed" };
  }
  const shown = showPage("tip_page");
  if (!shown.ok) {
    return { ok: false, code: shown.code, message: "showPage failed" };
  }
  const hidden = hidePage("tip_page");
  if (!hidden.ok) {
    return { ok: false, code: hidden.code, message: "hidePage failed" };
  }

  const bad = hidePage("tip_page");
  if (!bad.ok) {
    if (bad.code !== "page_not_open") {
      return { ok: false, code: bad.code, message: "expected page_not_open" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "page_not_open", message: "hiding a closed page must fail" };
}
