import { registerMenuTile } from "gtts:ui";
import type { MenuTileSpec } from "gtts:ui";

// "trophy" is pictures/trophy.png or pictures/trophy.svg of the mod. The mod hears of a press through
// on("tile_press", ...) of gtts:events.
export function run(): GttsExampleResult {
  const tile: MenuTileSpec = {
    id: "trophy_room",
    title: "Trophy room",
    subtitle: "Every cup you have won",
    picture: "trophy",
  };
  const added = registerMenuTile(tile);
  if (!added.ok) {
    return { ok: false, code: added.code, message: "registerMenuTile failed" };
  }

  const twice = registerMenuTile(tile);
  if (twice.ok || twice.code !== "duplicate_tile") {
    return { ok: false, code: "duplicate_tile", message: "the same id twice must fail" };
  }
  return { ok: true, value: null };
}
