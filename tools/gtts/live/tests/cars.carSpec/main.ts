// cars.carSpec: what the catalogue says, every field filled, and an unknown car is refused.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { carSpec } from "gtts:cars";
import { notify } from "gtts:ui";

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      const spec = carSpec("ac_427_sc_66");
      const unknown = carSpec("no_such_car");
      if (spec.ok && !unknown.ok) {
        const car = spec.value;
        notify("test id=" + car.carId + " name=[" + car.name + "] price=" + car.price + " sell=" + car.sellPrice + " year=" + car.year + " unknown=" + unknown.code);
        notify("test numbers=" + (car.category >= 0 && car.powerPs > 0 && car.powerPs < 10000 && car.massKg > 0 && car.lengthMm > 0 && car.widthMm > 0 && car.heightMm > 0));
        notify("test texts=" + (car.countryCode != "" && car.makerLabel != "" && car.tunerLabel != "" && car.torque != "" && car.drivetrain != "" && car.displacement != ""));
      }
    }
    return { ok: true, value: null };
  });
}
