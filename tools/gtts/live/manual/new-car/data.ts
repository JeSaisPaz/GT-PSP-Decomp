// A new car: the S2000 under its own name and price, sold by Honda's dealer.
import { addCar, addToDealer } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  const car = addCar("s2000_club", "s2000_99", { name: "S2000 Club Edition", price: 25000 });
  if (!car.ok) {
    return car;
  }
  return addToDealer("honda", { cars: ["s2000_club"] });
}
