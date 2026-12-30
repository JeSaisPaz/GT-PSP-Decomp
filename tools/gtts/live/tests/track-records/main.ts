// A time trial on a mod's track: the runner drives a lap along line.json and leaves. The game's records page has the
// time; after a start without the mod and one with it again, the same page still has it.
import { addCar, record } from "gtts:career";
import { selectCar } from "gtts:cars";
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { launchTimeTrial } from "gtts:gameplay";

const ROAD: string = "live-track-records:ring";
let launched: boolean = false;
let lapMs: int = 0;

function best(courseId: string): int {
  const kept = record(courseId);
  return kept.ok ? kept.value.bestTimeMs : -1;
}

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot" && !launched) {
      launched = true;
      log("start " + best(ROAD) + " backwards " + best("live-track-records:r_ring"));
      addCar("ac_427_sc_66");  // his own car: a lent one keeps no record
      selectCar("ac_427_sc_66");
      const trial = launchTimeTrial({ courseId: ROAD });
      log(trial.ok ? "launched" : trial.code + " " + trial.message);
    } else if (event.menuId == "QuickTimeAttackRoot") {
      log("page " + best(ROAD) + " backwards " + best("live-track-records:r_ring"));
    }
  });
  on("lap", (event) => {
    if (event.car == 0 && !event.replay && lapMs == 0) {
      lapMs = event.timeMs;
      log("lap " + event.lap + " valid " + event.valid + " " + event.timeMs);
    }
  });
}
