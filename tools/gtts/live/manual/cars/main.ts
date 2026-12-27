import { addGarageCar, carPrice, cars, carSpec, colours, currentCar, removeGarageCar, selectCar } from "gtts:cars";
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { formatCredits } from "gtts:time";

let lent: boolean = false;

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "TopRoot") { // Single Player: lend a car
      const spec = carSpec("_500_f_65");
      const price = carPrice("_500_f_65");
      if (spec.ok && price.ok) {
        const car = spec.value;
        log(`${car.name}: ${car.powerPs} PS, ${car.massKg} kg, ${car.drivetrain}, maker ${car.makerLabel}, ${formatCredits(price.value)}`);
      }
      const fiats = cars({ maker: "fiat" });
      const paints = colours("_500_f_65");
      if (fiats.ok && paints.ok) {
        log(`Fiat has ${fiats.value.length} cars; the 500 comes in ${paints.value.length} colours, first ${paints.value[0].name}`);
      }
      const added = addGarageCar("_500_f_65");
      lent = added.ok; // only a car this mod gave is taken back
      if (added.ok || added.code == "car_already_in_garage") {
        selectCar("_500_f_65");
        const mine = currentCar();
        if (mine.ok) {
          log(`you sit in the ${mine.value.name}`);
        }
      }
    } else if (event.menuId == "GTTopRoot" && lent) { // and take it back
      lent = false;
      const taken = removeGarageCar("_500_f_65");
      log(taken.ok ? "returned" : taken.code);
    }
  });
  on("car_change", (event) => log(`now in ${event.carId}`));
}
