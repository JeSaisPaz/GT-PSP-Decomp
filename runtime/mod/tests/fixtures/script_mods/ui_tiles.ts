import { clearPicture, drawPicture, menuTiles, registerMenuTile, removeMenuTile } from "gtts:ui";
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";

export function main(): void {
  registerMenuTile({ id: "used_cars", title: "Used cars", picture: "used_cars" });
  on("tile_press", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "tile_press" && payload.tileId == "used_cars") {
      const own = menuTiles();
      if (own.ok && own.value[0].title != "") {
        drawPicture({ id: "list", picture: "used_cars", x: 0, y: 0, width: 80, height: 68 });
        clearPicture("list");
        removeMenuTile(own.value[0].id);
      }
    }
    return { ok: true, value: null };
  });
}
