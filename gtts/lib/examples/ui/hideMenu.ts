import { defineMenu, hideMenu, showMenu } from "gtts:ui";

export function run(): GttsExampleResult {
  const defined = defineMenu({
    id: "pause_menu",
    title: "Paused",
    items: [{ id: "resume", label: "Resume", enabled: true }],
  });
  if (!defined.ok) {
    return { ok: false, code: defined.code, message: "defineMenu failed" };
  }
  const shown = showMenu("pause_menu");
  if (!shown.ok) {
    return { ok: false, code: shown.code, message: "showMenu failed" };
  }
  const hidden = hideMenu("pause_menu");
  if (!hidden.ok) {
    return { ok: false, code: hidden.code, message: "hideMenu failed" };
  }

  const bad = hideMenu("pause_menu");
  if (!bad.ok) {
    if (bad.code !== "menu_not_open") {
      return { ok: false, code: bad.code, message: "expected menu_not_open" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "menu_not_open", message: "hiding a closed menu must fail" };
}
