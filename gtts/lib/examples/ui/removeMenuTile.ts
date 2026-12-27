import { registerMenuTile, removeMenuTile } from "gtts:ui";

export function run(): GttsExampleResult {
  const added = registerMenuTile({ id: "trophy_room", title: "Trophy room", picture: "trophy" });
  if (!added.ok) {
    return { ok: false, code: added.code, message: "registerMenuTile failed" };
  }
  const removed = removeMenuTile("trophy_room");
  if (!removed.ok) {
    return { ok: false, code: removed.code, message: "removeMenuTile failed" };
  }
  const again = removeMenuTile("trophy_room");
  if (again.ok || again.code !== "unknown_tile") {
    return { ok: false, code: "unknown_tile", message: "a tile that is gone cannot be removed" };
  }
  return { ok: true, value: null };
}
