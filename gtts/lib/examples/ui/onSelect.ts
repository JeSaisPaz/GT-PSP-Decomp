import { defineMenu, onSelect, selectMenuItem, showMenu } from "gtts:ui";
import type { UiAction, UiResult } from "gtts:ui";

export function run(): GttsExampleResult {
  let selected: string = "";
  function handler(action: UiAction): UiResult<nil> {
    selected = action.itemId;
    return { ok: true, value: null };
  }
  const registered = onSelect("sample_menu", handler);
  if (!registered.ok) {
    return { ok: false, code: registered.code, message: "onSelect failed" };
  }
  if (registered.value <= 0) {
    return { ok: false, code: "invalid_handler", message: "expected positive subscription id" };
  }
  const defined = defineMenu({
    id: "sample_menu",
    title: "Sample",
    items: [
      { id: "start", label: "Start", enabled: true },
      { id: "options", label: "Options", enabled: true },
    ],
  });
  if (!defined.ok) return { ok: false, code: defined.code, message: "defineMenu failed" };
  const shown = showMenu("sample_menu");
  if (!shown.ok) return { ok: false, code: shown.code, message: "showMenu failed" };
  const picked = selectMenuItem("sample_menu", 0);
  if (!picked.ok) return { ok: false, code: picked.code, message: "selectMenuItem failed" };
  if (selected !== "start") return { ok: false, code: "invalid_handler", message: "select callback did not run" };
  const bad = onSelect("", handler);
  if (!bad.ok) {
    if (bad.code !== "invalid_id") return { ok: false, code: bad.code, message: "expected invalid_id" };
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_id", message: "empty container id must fail" };
}
