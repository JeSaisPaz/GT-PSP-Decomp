// A new car and one of the game's, both with a model of the mod.
import { addCar, setCarModel } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  const car = addCar("box", "s2000_99", { name: "Box", price: 1000, model: "cars/box.gtcar" });
  if (!car.ok) {
    return car;
  }
  return setCarModel("_500_f_65", { model: "cars/box.gtcar" });
}
