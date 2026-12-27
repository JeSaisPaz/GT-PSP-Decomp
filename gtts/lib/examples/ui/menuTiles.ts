import { menuTiles, registerMenuTile } from "gtts:ui";

export function run(): GttsExampleResult {
  const added = registerMenuTile({ id: "trophy_room", title: "Trophy room", picture: "trophy" });
  if (!added.ok) {
    return { ok: false, code: added.code, message: "registerMenuTile failed" };
  }
  const tiles = menuTiles();
  if (!tiles.ok) {
    return { ok: false, code: tiles.code, message: "menuTiles failed" };
  }
  if (tiles.value.length !== 1 || tiles.value[0].id !== "trophy_room") {
    return { ok: false, code: "unknown_tile", message: "expected the tile just registered" };
  }
  return { ok: true, value: null };
}
