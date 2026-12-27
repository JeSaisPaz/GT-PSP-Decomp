import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { clearPicture, drawPicture, menuTiles, notify, registerMenuTile, removeMenuTile } from "gtts:ui";

let presses: int = 0;

export function main(): void {
  registerMenuTile({ id: "flag", title: "Flag", subtitle: "Show the flag", picture: "flag" });
  registerMenuTile({ id: "spare", title: "Spare", picture: "flag" });
  removeMenuTile("spare");
  const tiles = menuTiles();
  if (tiles.ok) {
    log(`my tiles: ${tiles.value.map((tile) => tile.title).join(", ")}`);
  }

  on("tile_press", (event) => {
    presses = presses + 1;
    if (presses % 2 == 1) {
      drawPicture({ id: "big", picture: "flag", x: 160, y: 60, width: 160, height: 136 });
      notify("Press again to take the flag away.");
    } else {
      clearPicture("big");
    }
    log(`tile ${event.tileId}, press ${presses}`);
  });
}
