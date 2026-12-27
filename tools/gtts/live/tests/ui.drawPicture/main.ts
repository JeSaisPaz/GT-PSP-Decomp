// ui.drawPicture: a picture in the mod's folder is drawn on the main menu; a second call moves it; a
// name the mod does not ship and a place outside of the screen are errors.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { drawPicture, notify } from "gtts:ui";

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      drawPicture({ id: "badge", picture: "badge", x: 0, y: 0, width: 32, height: 32 });
      const moved = drawPicture({ id: "badge", picture: "badge", x: 140, y: 18, width: 64, height: 64 });
      const missing = drawPicture({ id: "other", picture: "missing", x: 0, y: 0, width: 32, height: 32 });
      const outside = drawPicture({ id: "other", picture: "badge", x: 470, y: 0, width: 32, height: 32 });
      if (moved.ok && !missing.ok && !outside.ok) {
        notify("drawn, " + missing.code + ", " + outside.code);
      }
    }
    return { ok: true, value: null };
  });
}
