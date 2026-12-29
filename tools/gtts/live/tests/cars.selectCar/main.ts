// cars.selectCar: the game drives the selected car when Single Player opens; of one owned in two colours the one asked for.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { addCar } from "gtts:career";
import { currentCar, giveCar, removeGarageCar, selectCar } from "gtts:cars";
import { log } from "gtts:devtools";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      // The save may not own it.
      addCar("ac_427_sc_66");
      // The save may own it in every colour.
      while (removeGarageCar("integra_r_98").ok) {
      }
      giveCar("integra_r_98", 0);
      giveCar("integra_r_98", 2);
      const red = selectCar("integra_r_98", 2);
      const now = currentCar();
      const none = selectCar("integra_r_98", 1);
      const wrong = selectCar("integra_r_98", 99);
      log(`colour ${red.ok} ${now.ok ? now.value.carId + " " + now.value.colour : ""} ${none.ok ? "" : none.code} ${wrong.ok ? "" : wrong.code}`);
      const chosen = selectCar("ac_427_sc_66");
      const unknown = selectCar("no_such_car");
      if (chosen.ok && !unknown.ok) {
        notify("test selected unknown=" + unknown.code);
      }
    }
    return { ok: true, value: null };
  });
}
