// A race to hear them: in the S2000, and after it in a car that keeps its own engine.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { car, launchRace } from "gtts:gameplay";
import { every } from "gtts:time";

const cars: string[] = ["s2000_99", "r34_gtr_v_99"];
let next: int = 0;

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot" && next < cars.length) {
      launchRace({ courseId: "autumn_ps2", laps: 2, playerCarId: cars[next], opponents: [{ carId: "_500_f_65", aiSkill: 50 }] });
      next += 1;
    }
  });
  every(100, () => {
    const mine = car(0);
    if (mine.ok) {
      log(`rpm ${mine.value.rpm}`);
    }
  });
}
