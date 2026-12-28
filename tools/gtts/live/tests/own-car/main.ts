import { on } from "gtts:events";
import { launchRace } from "gtts:gameplay";

let started: boolean = false;

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot" && !started) {
      started = true;
      launchRace({ courseId: "autumn_ps2", laps: 2, playerCarId: "box", opponents: [{ carId: "_500_f_65", aiSkill: 50 }] });
    }
  });
}
