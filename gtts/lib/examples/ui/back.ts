import { back, defineMenu, onBack, showMenu } from "gtts:ui";
import type { UiAction, UiResult } from "gtts:ui";

export function run(): GttsExampleResult {
  let backed: boolean = false;
  function handler(action: UiAction): UiResult<nil> {
    if (action.kind === "back") backed = true;
    return { ok: true, value: null };
  }
  const registered = onBack("pause_menu", handler);
  if (!registered.ok) return { ok: false, code: registered.code, message: "onBack failed" };
  const defined = defineMenu({
    id: "pause_menu",
    title: "Paused",
    items: [{ id: "resume", label: "Resume", enabled: true }],
  });
  if (!defined.ok) return { ok: false, code: defined.code, message: "defineMenu failed" };
  const shown = showMenu("pause_menu");
  if (!shown.ok) return { ok: false, code: shown.code, message: "showMenu failed" };
  const fired = back("pause_menu");
  if (!fired.ok) return { ok: false, code: fired.code, message: "back failed" };
  if (!backed) return { ok: false, code: "invalid_handler", message: "onBack handler did not run" };
  const bad = back("missing_menu");
  if (!bad.ok) {
    if (bad.code !== "unknown_container") return { ok: false, code: bad.code, message: "expected unknown_container" };
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_container", message: "missing container must fail" };
}
