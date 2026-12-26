import { defineMenu } from "gtts:ui";
import type { MenuSpec } from "gtts:ui";

export function run(): GttsExampleResult {
  const spec: MenuSpec = {
    id: "pause_menu",
    title: "Paused",
    items: [
      { id: "resume", label: "Resume", enabled: true },
      { id: "quit", label: "Quit", enabled: true },
    ],
  };
  const defined = defineMenu(spec);
  if (!defined.ok) {
    return { ok: false, code: defined.code, message: "defineMenu failed" };
  }

  const bad = defineMenu({ id: "", title: "Broken", items: spec.items });
  if (!bad.ok) {
    if (bad.code !== "invalid_id") {
      return { ok: false, code: bad.code, message: "expected invalid_id" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_id", message: "empty menu id must fail" };
}
