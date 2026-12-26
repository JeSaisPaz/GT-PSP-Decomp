// Puts the mod's own message in the main menu's news ticker, in the game's language.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { notify } from "gtts:ui";

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      if (payload.language == "fr") {
        notify("Un mod GTTS vous dit bonjour !");
      } else if (payload.language == "es") {
        notify("¡Un mod GTTS te saluda!");
      } else {
        notify("Hello from a GTTS mod!");
      }
    }
    return { ok: true, value: null };
  });
}
