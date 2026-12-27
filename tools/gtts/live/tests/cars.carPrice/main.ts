// cars.carPrice: the catalogue's price, and an unknown car is refused.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { carPrice } from "gtts:cars";
import { notify } from "gtts:ui";

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      const price = carPrice("ac_427_sc_66");
      const unknown = carPrice("no_such_car");
      if (price.ok && !unknown.ok) {
        notify("test price=" + price.value + " unknown=" + unknown.code);
      }
    }
    return { ok: true, value: null };
  });
}
