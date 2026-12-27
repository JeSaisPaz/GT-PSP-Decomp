// cars.currentCar: inside Single Player it names the car the game says the player drives, and in the
// main menu it names none.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { currentCar } from "gtts:cars";
import { notify } from "gtts:ui";

let inside: string = "not asked";
let named: boolean = false;
let visits: int = 0;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && (payload.menuId == "GTTopRoot" || payload.menuId == "TopRoot")) {
      const car = currentCar();
      if (car.ok) {
        if (payload.menuId == "TopRoot") {
          inside = car.value.carId;
          named = car.value.name != "";
        } else {
          visits = visits + 1;
          notify("test visit=" + visits + " inside=[" + inside + "] named=" + named + " menu=[" + car.value.carId + "]");
        }
      }
    }
    return { ok: true, value: null };
  });
}
