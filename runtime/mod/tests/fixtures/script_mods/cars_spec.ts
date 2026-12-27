import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { carPrice, carSpec, currentCar } from "gtts:cars";
import { notify } from "gtts:ui";

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open") {
      // A new career drives no car yet: the spec is read all the same.
      const car = currentCar();
      if (car.ok) {
        const id = car.value.carId == "" ? "ac_427_sc_66" : car.value.carId;
        const spec = carSpec(id);
        const price = carPrice(id);
        if (spec.ok && price.ok) {
          notify(
            spec.value.name +
              " [" +
              spec.value.countryCode +
              "/" +
              spec.value.makerLabel +
              "/" +
              spec.value.tunerLabel +
              "] " +
              spec.value.drivetrain +
              " " +
              spec.value.powerPs +
              "PS " +
              spec.value.torque +
              " " +
              spec.value.massKg +
              "kg " +
              spec.value.lengthMm +
              "x" +
              spec.value.widthMm +
              "x" +
              spec.value.heightMm +
              " " +
              spec.value.displacement +
              " " +
              price.value +
              "/" +
              spec.value.sellPrice,
          );
        }
      }
    }
    return { ok: true, value: null };
  });
}
