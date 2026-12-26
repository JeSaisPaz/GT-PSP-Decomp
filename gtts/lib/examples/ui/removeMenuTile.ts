import { registerMenuTile, removeMenuTile } from "gtts:ui";

export function run(): GttsExampleResult {
  const added = registerMenuTile({
    id: "career_hub",
    page: 1,
    title: "Career Mode",
    subtitle: "Unified GT3-GT6 career events.",
    iconId: "",
    targetMenuId: "career_menu",
  });
  if (!added.ok) {
    return { ok: false, code: added.code, message: "registerMenuTile failed" };
  }

  const removed = removeMenuTile("career_hub");
  if (!removed.ok) {
    return { ok: false, code: removed.code, message: "removeMenuTile failed" };
  }

  const missing = removeMenuTile("career_hub");
  if (!missing.ok) {
    if (missing.code !== "unknown_tile") {
      return { ok: false, code: missing.code, message: "expected unknown_tile" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_tile", message: "removing twice must fail" };
}
