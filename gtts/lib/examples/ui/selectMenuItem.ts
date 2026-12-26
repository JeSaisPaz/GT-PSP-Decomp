import { defineMenu, selectMenuItem, showMenu } from "gtts:ui";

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
  const closed = selectMenuItem("pause_menu", 0);
  if (!closed.ok) {
    if (closed.code !== "menu_not_open") {
      return { ok: false, code: closed.code, message: "expected menu_not_open" };
    }
  } else {
    return { ok: false, code: "menu_not_open", message: "selecting on a closed menu must fail" };
  }
  const shown = showMenu("pause_menu");
  if (!shown.ok) {
    return { ok: false, code: shown.code, message: "showMenu failed" };
  }
  const picked = selectMenuItem("pause_menu", 1);
  if (!picked.ok) {
    return { ok: false, code: picked.code, message: "selectMenuItem failed" };
  }

  const bad = selectMenuItem("pause_menu", 5);
  if (!bad.ok) {
    if (bad.code !== "index_out_of_range") {
      return { ok: false, code: bad.code, message: "expected index_out_of_range" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "index_out_of_range", message: "out-of-range index must fail" };
}
