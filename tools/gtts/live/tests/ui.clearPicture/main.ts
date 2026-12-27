// ui.clearPicture: a drawn picture is taken away once; what is not drawn is an error.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { clearPicture, drawPicture, notify } from "gtts:ui";

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      drawPicture({ id: "badge", picture: "badge", x: 140, y: 18, width: 64, height: 64 });
      const cleared = clearPicture("badge");
      const again = clearPicture("badge");
      if (cleared.ok && !again.ok) {
        notify("cleared, " + again.code);
      }
    }
    return { ok: true, value: null };
  });
}
