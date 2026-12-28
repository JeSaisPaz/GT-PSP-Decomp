// Race after race: a car with a model of its own is gone after its race, and other cars lie where it was.
import { on } from "gtts:events";
import { launchRace, restartRace } from "gtts:gameplay";
import { after } from "gtts:time";

const cars: string[][] = [["box", "_500_f_65"], ["s2000_99", "viper_gts_99"], ["r34_gtr_v_99", "_500_f_65"], ["box", "viper_gts_99"]];
let next: int = 0;
let again: boolean = true;

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot" && next < cars.length) {
      launchRace({ courseId: "suzuka_east_ps2", laps: 1, playerCarId: cars[next][0], opponents: [{ carId: cars[next][1], aiSkill: 50 }] });
      next += 1;
    }
  });
  on("race_go", (event) => {
    if (!event.replay && again) {
      again = false;
      after(5000, () => { restartRace(); });
    }
  });
}
