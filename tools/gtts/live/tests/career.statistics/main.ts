// career.statistics: a car more in the garage is one more in the totals.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { addCar, statistics } from "gtts:career";

let done: boolean = false;

export function main(): void {
  on("menu_open", (menu: MenuOpenPayload): void => {
    if (menu.menuId != "GTTopRoot" || done) {
      return;
    }
    done = true;
    const before = statistics();
    addCar("ac_427_sc_66");
    const after = statistics();
    if (before.ok && after.ok) {
      log("cars +" + (after.value.cars - before.value.cars) + ", the rest the same " +
        (before.value.earned == after.value.earned && before.value.wins == after.value.wins && before.value.kilometres == after.value.kilometres));
    }
  });
}
