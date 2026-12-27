// The car of a launched race leaves the garage before the race starts: the launch ends as "left", the menu stays.
import { giveCar, removeGarageCar, selectCar } from "gtts:cars";
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { launchRace } from "gtts:gameplay";

let done: boolean = false;

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId != "GTTopRoot" || done) {
      return;
    }
    done = true;
    giveCar("ka_01");
    selectCar("ka_01");
    const race = launchRace({
      courseId: "suzuka_east_ps2", laps: 1, opponents: [],
      onEnd: (result) => {
        log("ended finished=" + result.finished + " reason=" + result.reason);
        selectCar("impreza_lm_race_00");
      },
    });
    log("launched: " + (race.ok ? "ok" : race.code));
    while (removeGarageCar("ka_01").ok) {
    }
  });
}
