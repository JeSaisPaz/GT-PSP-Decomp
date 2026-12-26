import { currentCar, garageCars, selectCar } from "gtts:cars";
import type { CarsResult } from "gtts:cars";

export function main(): CarsResult<nil> {
  const garage = garageCars();
  if (!garage.ok) {
    return garage;
  }
  const current = currentCar();
  if (!current.ok) {
    return current;
  }
  const selected = selectCar(current.value.carId);
  if (!selected.ok) {
    return selected;
  }
  return { ok: true, value: null };
}
