// The pad alone reaches and presses every tile of a mod, over two pages, by the arrows of the main menu.
// Each press of the drive file lets the button go: a held direction repeats and runs on to an arrow.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { registerMenuTile } from "gtts:ui";

export function main(): void {
  for (const id of ["t0", "t1", "t2", "t3", "t4"]) {
    registerMenuTile({ id, title: id });
  }
  on("tile_press", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "tile_press") {
      log("pressed " + payload.tileId);
    }
    return { ok: true, value: null };
  });
}
