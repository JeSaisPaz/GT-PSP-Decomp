// A car of another mod that the launcher painted: its name and data, bought, raced and in the replay; and kept while the
// other mod is off (`livery off` in run.py).
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { credits } from "gtts:career";
import { buyCar, carPrice, carSpec, colours, dealers, selectCar } from "gtts:cars";
import { launchRace } from "gtts:gameplay";
import { openPage } from "gtts:ui";

const ID: string = "l_night_e0ea061c";
let times: int = 0;

function launch(): void {
  launchRace({ courseId: "autumn_ps2", laps: 2, playerCarId: ID, opponents: [{ carId: "box", aiSkill: 50 }] });
}

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId != "GTTopRoot") {
      return;
    }
    times += 1;
    if (times > 1) {
      return;
    }
    if (selectCar(ID, 0).ok) {
      log("still in the garage");
      return;
    }
    const spec = carSpec(ID), like = carSpec("box"), colour = colours(ID), today = dealers();
    if (!spec.ok || !like.ok || !colour.ok || !today.ok) {
      return;
    }
    log(spec.value.name + ", " + spec.value.makerLabel + ", in " + colour.value[0].name);
    log("as the other mod's: " + (spec.value.price == 1000 && spec.value.price == like.value.price && spec.value.powerPs == like.value.powerPs));
    log("sold today: " + today.value.includes("honda"));
    const before = credits(), price = carPrice(ID), bought = buyCar(ID, 0), after = credits();
    if (before.ok && price.ok && after.ok) {
      log("bought: " + bought.ok + ", for its price: " + (before.value - after.value == price.value));
    }
    selectCar(ID, 0);
    openPage({ title: "", car: { carId: ID, colour: 0 }, items: [{ kind: "button", id: "go", text: "Go", onPress: launch }] });
  });
}
