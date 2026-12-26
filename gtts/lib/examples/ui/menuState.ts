import { defineMenu, menuState, selectMenuItem, showMenu } from "gtts:ui";

export function run(): GttsExampleResult {
  const defined = defineMenu({
    id: "pause_menu",
    title: "Paused",
    items: [
      { id: "resume", label: "Resume", enabled: true },
      { id: "quit", label: "Quit", enabled: true },
    ],
  });
  if (!defined.ok) {
    return { ok: false, code: defined.code, message: "defineMenu failed" };
  }
  const shown = showMenu("pause_menu");
  if (!shown.ok) {
    return { ok: false, code: shown.code, message: "showMenu failed" };
  }
  const selected = selectMenuItem("pause_menu", 1);
  if (!selected.ok) {
    return { ok: false, code: selected.code, message: "selectMenuItem failed" };
  }
  const state = menuState("pause_menu");
  if (!state.ok) {
    return { ok: false, code: state.code, message: "menuState failed" };
  }
  if (state.value.open !== true || state.value.selected !== 1 || state.value.chosen !== "quit") {
    return { ok: false, code: "menu_not_open", message: "menu state did not reflect the selection" };
  }

  const bad = menuState("missing_menu");
  if (!bad.ok) {
    if (bad.code !== "unknown_menu") {
      return { ok: false, code: bad.code, message: "expected unknown_menu" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_menu", message: "unknown menu must fail" };
}
