// The test connection's `reload`: the first version of the mod. The file versions/<name>.ts takes its place while the
// game runs; what this one registered (handler, timer, tile, picture) must be gone then, and what it saved still there.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { get, set } from "gtts:save";
import { every } from "gtts:time";
import { drawPicture, registerMenuTile } from "gtts:ui";

let ticks: int = 0;

export function main(): void {
  log("first: main");
  set("kept", "by the first");
  on("career_ready", () => {
    log("first: career ready");
  });
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot") {
      drawPicture({ id: "badge", picture: "badge", x: 140, y: 18, width: 64, height: 64 });
    }
  });
  every(500, () => {
    ticks = ticks + 1;
    if (ticks == 1) {
      log("first: timer");
    }
    if (ticks == 8) {
      log("first: timer still runs");
    }
  });
  const tile = registerMenuTile({ id: "one", title: "First", picture: "badge" });
  log("first: tile " + tile.ok);
}
