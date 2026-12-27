// ui.notify: each message reaches the news line of the main menu, in order.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { notify } from "gtts:ui";

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      const first = notify("Hello from the live test");
      // The result is read as a mod would: a function that answers nothing crashes the game here.
      if (first.ok) {
        notify("language " + payload.language);
      }
      // What is no text of 1 to 256 bytes is refused and reaches nothing.
      const missing: Record<string, string> = {};
      let long: string = "0123456";
      let i: int = 0;
      while (i < 25) {
        long = long + "0123456789";
        i = i + 1;
      }
      const none = notify(missing["text"]);
      const empty = notify("  ");
      const number = notify(5 as unknown as string);
      const over = notify(long);
      if (!none.ok && !empty.ok && !number.ok && !over.ok) {
        notify("refused " + none.code + " " + empty.code + " " + number.code + " " + over.code);
      }
    }
    return { ok: true, value: null };
  });
}
