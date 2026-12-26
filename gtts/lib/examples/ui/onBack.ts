import { back, definePage, onBack, showPage } from "gtts:ui";
import type { UiAction, UiResult } from "gtts:ui";

export function run(): GttsExampleResult {
  let backed: boolean = false;
  function handler(action: UiAction): UiResult<nil> {
    if (action.kind === "back" && action.containerId === "sample_page") backed = true;
    return { ok: true, value: null };
  }
  const registered = onBack("sample_page", handler);
  if (!registered.ok) return { ok: false, code: registered.code, message: "onBack failed" };
  const defined = definePage({ id: "sample_page", title: "Sample", lines: ["Press back"] });
  if (!defined.ok) return { ok: false, code: defined.code, message: "definePage failed" };
  const shown = showPage("sample_page");
  if (!shown.ok) return { ok: false, code: shown.code, message: "showPage failed" };
  const fired = back("sample_page");
  if (!fired.ok) return { ok: false, code: fired.code, message: "back failed" };
  if (!backed) return { ok: false, code: "invalid_handler", message: "back callback did not run" };
  const bad = onBack("", handler);
  if (!bad.ok) {
    if (bad.code !== "invalid_id") return { ok: false, code: bad.code, message: "expected invalid_id" };
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_id", message: "empty container id must fail" };
}
