// ui.menuTiles: the mod's own tiles in their order, as copies.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { menuTiles, notify, registerMenuTile } from "gtts:ui";

export function main(): void {
  registerMenuTile({ id: "first", title: "First", picture: "badge" });
  registerMenuTile({ id: "second", title: "Second", subtitle: "of two", picture: "badge" });
  on("tile_press", (payload: EventPayload): EventsResult<nil> => {
    const before = menuTiles();
    if (payload.kind == "tile_press" && before.ok) {
      before.value.pop();
      const after = menuTiles();
      if (after.ok) {
        notify(payload.tileId + " of " + after.value.length + ", " + after.value[1].title + " " + after.value[1].subtitle);
      }
    }
    return { ok: true, value: null };
  });
}
