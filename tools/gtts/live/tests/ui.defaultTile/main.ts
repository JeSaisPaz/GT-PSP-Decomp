// A tile without a picture shows the library's own (registerMenuTile); a picture the mod does not have is refused.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { menuTiles, notify, registerMenuTile } from "gtts:ui";

export function main(): void {
  registerMenuTile({ id: "plain", title: "No picture" });
  const wrong = registerMenuTile({ id: "wrong", title: "Wrong name", picture: "missing" });
  on("tile_press", (payload: EventPayload): EventsResult<nil> => {
    const mine = menuTiles();
    if (payload.kind == "tile_press" && mine.ok && !wrong.ok) {
      notify(payload.tileId + " of " + mine.value.length + ", " + mine.value[0].picture + ", " + wrong.code);
    }
    return { ok: true, value: null };
  });
}
