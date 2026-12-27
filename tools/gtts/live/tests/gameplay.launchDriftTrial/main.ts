import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { EventPayload } from "gtts:events";
import { launchDriftTrial } from "gtts:gameplay";
import type { RaceResult } from "gtts:gameplay";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): void => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const setup = launchDriftTrial({ courseId: "suzuka_east_ps2", carId: "s2000_99", playerSetup: { springFront: 11 } });
      const car = launchDriftTrial({ courseId: "suzuka_east_ps2", carId: "no_such_car" });
      const trial = launchDriftTrial({
        courseId: "suzuka_east_ps2",
        carId: "s2000_99",
        playerSetup: { springFront: 10, tyresRear: "R1" },
        onEnd: (r: RaceResult): void => {
          log("ended finished=" + r.finished + " reason=" + r.reason);
        },
      });
      const again = launchDriftTrial({ courseId: "suzuka_east_ps2", carId: "s2000_99" });
      if (!setup.ok && !car.ok && trial.ok && !again.ok) {
        log("test " + setup.code + " " + car.code + " " + again.code);
      }
    }
  });
}
