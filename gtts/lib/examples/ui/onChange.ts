import { defineMenu, onChange, selectMenuItem, showMenu } from "gtts:ui";
import type { UiAction, UiResult } from "gtts:ui";

export function run(): GttsExampleResult {
  let changed: string = "";
  function handler(action: UiAction): UiResult<nil> {
    if (action.kind === "change") changed = action.itemId;
    return { ok: true, value: null };
  }
  const registered = onChange("sample_menu", handler);
  if (!registered.ok) return { ok: false, code: registered.code, message: "onChange failed" };
  const defined = defineMenu({
    id: "sample_menu",
    title: "Sample",
    items: [
      { id: "one", label: "One", enabled: true },
      { id: "two", label: "Two", enabled: true },
    ],
  });
  if (!defined.ok) return { ok: false, code: defined.code, message: "defineMenu failed" };
  const shown = showMenu("sample_menu");
  if (!shown.ok) return { ok: false, code: shown.code, message: "showMenu failed" };
  const picked = selectMenuItem("sample_menu", 1);
  if (!picked.ok) return { ok: false, code: picked.code, message: "selectMenuItem failed" };
  if (changed !== "two") return { ok: false, code: "invalid_handler", message: "change callback did not run" };
  const bad = onChange("Bad", handler);
  if (!bad.ok) {
    if (bad.code !== "invalid_id") return { ok: false, code: bad.code, message: "expected invalid_id" };
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_id", message: "invalid container id must fail" };
}
