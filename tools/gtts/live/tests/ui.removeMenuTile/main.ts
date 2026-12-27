// ui.removeMenuTile: a removed tile is gone from the page, so the first one left gets the press.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { notify, registerMenuTile, removeMenuTile } from "gtts:ui";

export function main(): void {
  registerMenuTile({ id: "first", title: "First", picture: "badge" });
  registerMenuTile({ id: "second", title: "Second", picture: "badge" });
  removeMenuTile("first");
  const again = removeMenuTile("first");
  on("tile_press", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "tile_press" && !again.ok) {
      notify("pressed " + payload.tileId + ", " + again.code);
    }
    return { ok: true, value: null };
  });
}
