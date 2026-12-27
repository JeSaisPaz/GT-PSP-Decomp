// ui.registerMenuTile: the tile is on the main menu's next page and its press is the mod's event; the
// same id again is an error.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { notify, registerMenuTile } from "gtts:ui";

export function main(): void {
  registerMenuTile({ id: "live", title: "Live test", subtitle: "a tile", picture: "badge" });
  const again = registerMenuTile({ id: "live", title: "Again", picture: "badge" });
  on("tile_press", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "tile_press" && !again.ok) {
      notify("pressed " + payload.tileId + ", " + again.code);
    }
    return { ok: true, value: null };
  });
}
