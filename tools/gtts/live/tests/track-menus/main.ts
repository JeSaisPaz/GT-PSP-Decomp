// The menus with a mod's track from A to B, two times of day: Single Player offers one lap only, and asks for the time
// of day at the start button; the way there twice, as each stay in the menus has loaded them anew.
import { addCar } from "gtts:career";
import { selectCar } from "gtts:cars";
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { car, race } from "gtts:gameplay";
import { place } from "gtts:physics";

let first: boolean = true;
let grids: int = 0;
let at: float = 0.0;

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot" && first) {
      first = false;
      addCar("s2000_99");
      selectCar("s2000_99");
    }
  });
  on("race_grid", (event) => {
    const now = race();
    log("grid " + (now.ok ? now.value.courseId + " laps " + now.value.laps : "?") + " cars " + event.cars);
    grids = grids + 1;
    at = grids == 2 ? 500.0 : 0.0;  // the trial
  });
  on("frame", (event) => {
    const me = car(0);
    if (event.place == "race" && me.ok && me.value.lapTimeMs > 1000 && at > 0.0 && at < 3800.0) {
      at = at + 4.0;
      place(0, at);
    }
  });
  on("lap", (event) => {
    at = 0.0;  // behind the finish the road ends; there is no metre to put the car down on
    log("lap " + event.lap + " of car " + event.car);
  });
}
