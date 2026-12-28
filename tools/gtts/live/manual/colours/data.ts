// A car with colours of its own: each has a name, its colour dot and, when you give one, a picture.
import { addCar, addToDealer } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  const car = addCar("s2000_sunset", "s2000_99", {
    name: "S2000 Sunset", price: 27000,
    colours: [
      { name: "Sunset Orange", colour: "#ff6a00", picture: "cars/s2000_sunset.0.png" },
      { name: "Dusk Violet", colour: "#5a2d82" },
    ],
  });
  if (!car.ok) {
    return car;
  }
  return addToDealer("honda", { cars: ["s2000_sunset"] });
}
