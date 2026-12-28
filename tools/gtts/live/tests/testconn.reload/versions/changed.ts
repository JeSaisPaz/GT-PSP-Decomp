// The changed version: the same tile and picture ids, which the first one must have given up.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { get } from "gtts:save";
import { drawPicture, registerMenuTile } from "gtts:ui";

export function main(): void {
  log("changed: main, saved " + (get("kept") as any).value);
  on("game_start", () => {
    log("changed: game start");
  });
  on("career_ready", () => {
    log("changed: career ready");
  });
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot") {
      drawPicture({ id: "badge", picture: "badge", x: 140, y: 18, width: 64, height: 64 });
    }
  });
  const tile = registerMenuTile({ id: "one", title: "Changed", picture: "badge" });
  log("changed: tile " + tile.ok);
}
