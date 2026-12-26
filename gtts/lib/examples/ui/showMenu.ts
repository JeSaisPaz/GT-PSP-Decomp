import { defineMenu, showMenu } from "gtts:ui";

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

  const bad = showMenu("missing_menu");
  if (!bad.ok) {
    if (bad.code !== "unknown_menu") {
      return { ok: false, code: bad.code, message: "expected unknown_menu" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_menu", message: "showing an undefined menu must fail" };
}
