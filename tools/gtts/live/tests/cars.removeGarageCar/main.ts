// cars.removeGarageCar: the game's own garage holds one less afterwards.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { addCar } from "gtts:career";
import { removeGarageCar } from "gtts:cars";
import { notify } from "gtts:ui";

let added: boolean = false;
let removed: boolean = false;
// What removeGarageCar answered, reported at the next main menu: Single Player has no news line.
let answer: string = "not asked";

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      if (!added) {
        // One more than the save has, so that there is one to take.
        added = true;
        addCar("ac_427_sc_66");
      } else {
        notify("test " + answer);
      }
    }
    if (payload.kind == "menu_open" && payload.menuId == "TopRoot" && !removed) {
      removed = true;
      const gone = removeGarageCar("ac_427_sc_66");
      const unknown = removeGarageCar("no_such_car");
      if (gone.ok && !unknown.ok) {
        answer = "removed unknown=" + unknown.code;
      }
    }
    return { ok: true, value: null };
  });
}
