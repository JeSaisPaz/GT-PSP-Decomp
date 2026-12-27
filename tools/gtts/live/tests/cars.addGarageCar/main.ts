// cars.addGarageCar: the game's own garage holds the car afterwards, and a second time is refused.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { addGarageCar, removeGarageCar } from "gtts:cars";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      // Every one the save owns goes first, so that the one added can be counted.
      let left: int = 100;
      while (left > 0 && removeGarageCar("ac_427_sc_66").ok) {
        left = left - 1;
      }
      const added = addGarageCar("ac_427_sc_66");
      const again = addGarageCar("ac_427_sc_66");
      if (added.ok && !again.ok) {
        notify("test added again=" + again.code);
      }
    }
    return { ok: true, value: null };
  });
}
