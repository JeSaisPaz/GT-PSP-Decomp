// A car the launcher painted: its name, who sells it, bought, raced and in the replay (`livery` in run.py).
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { credits } from "gtts:career";
import { addGarageCar, buyCar, carPrice, carSpec, colours, dealers } from "gtts:cars";
import { launchRace } from "gtts:gameplay";
import { openPage } from "gtts:ui";

const ID: string = "l_night_028268a2";
let times: int = 0;

function launch(): void {
  launchRace({ courseId: "autumn_ps2", laps: 2, playerCarId: ID, opponents: [{ carId: ID, aiSkill: 50 }] });
}

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId != "GTTopRoot") {
      return;
    }
    times += 1;
    if (times == 1) {
      const spec = carSpec(ID), like = carSpec("integra_r_98"), colour = colours(ID), today = dealers();
      if (spec.ok && like.ok && colour.ok && today.ok) {
        log(spec.value.name + ", " + spec.value.makerLabel + ", in " + colour.value[0].name);
        log("as the original: " + (spec.value.price == like.value.price && spec.value.powerPs == like.value.powerPs));
        log("sold today: " + today.value.includes("honda"));
      }
      const before = credits(), price = carPrice(ID), bought = buyCar(ID, 0), after = credits();
      if (before.ok && price.ok && after.ok) {
        log("bought: " + bought.ok + ", for its price: " + (before.value - after.value == price.value));
      }
      openPage({ title: "", car: { carId: ID, colour: 0 }, items: [{ kind: "button", id: "go", text: "Go", onPress: launch }] });
    } else if (times == 2) {
      const again = addGarageCar(ID);
      log("still in the garage: " + (!again.ok && again.code == "car_already_in_garage"));
    }
  });
}
