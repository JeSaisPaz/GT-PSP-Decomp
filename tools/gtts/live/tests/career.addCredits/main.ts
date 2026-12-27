// career.addCredits: the game's own balance changes, up and down, and stays changed.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { addCredits } from "gtts:career";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const up = addCredits(1234);
      const down = addCredits(-234);
      // Out of the 0 to 999999999 the balance may hold, or not a whole number: nothing changes.
      const missing: Record<string, int> = {};
      const under = addCredits(-999999999);
      const over = addCredits(999999999);
      const none = addCredits(missing["delta"]);
      const text = addCredits("5" as unknown as int);
      if (up.ok && down.ok) {
        notify("test up=" + up.value + " down=" + down.value);
      }
      if (!under.ok && !over.ok && !none.ok && !text.ok) {
        notify("test refused " + under.code + " " + over.code + " " + none.code + " " + text.code);
      }
    }
    return { ok: true, value: null };
  });
}
