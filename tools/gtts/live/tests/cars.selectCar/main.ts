// cars.selectCar: the game drives the selected car when Single Player opens.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { addCar } from "gtts:career";
import { selectCar } from "gtts:cars";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      // The save may not own it.
      addCar("ac_427_sc_66");
      const chosen = selectCar("ac_427_sc_66");
      const unknown = selectCar("no_such_car");
      if (chosen.ok && !unknown.ok) {
        notify("test selected unknown=" + unknown.code);
      }
    }
    return { ok: true, value: null };
  });
}
