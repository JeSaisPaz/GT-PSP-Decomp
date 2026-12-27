// career.credits: the balance it answers is the one the game holds.
//
// Keep the members read straight off the calls. The game's VM frees a returned value that nothing
// holds as a member of it is read, and crashed here until the compiler held it first.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { credits } from "gtts:career";
import type { CareerOk } from "gtts:career";
import { notify } from "gtts:ui";

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      if (credits().ok) {
        notify("test credits=" + (credits() as CareerOk<int>).value);
      }
    }
    return { ok: true, value: null };
  });
}
