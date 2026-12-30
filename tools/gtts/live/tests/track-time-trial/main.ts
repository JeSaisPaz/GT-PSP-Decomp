// The time trial on a mod's track from A to B: from the grid to the finish, then the pause menu with "Restart", which
// the runner presses; the next run has the same way before it. The mod puts the car down, so no time enters the records.
import { addCar, record } from "gtts:career";
import { selectCar } from "gtts:cars";
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { car, endRace, launchDriftTrial, launchTimeTrial } from "gtts:gameplay";
import { place } from "gtts:physics";

const ROAD: string = "live-track-time-trial:road";
let step: int = 0;
let run: int = 0;
let sweep: float = 0.0;
let finished: boolean = false;
let best: int = 0;

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot" && step == 0) {
      step = 1;
      addCar("ac_427_sc_66");  // his own car: a lent one keeps no record
      selectCar("ac_427_sc_66");
      const drift = launchDriftTrial({ courseId: ROAD, fullLap: true });
      log("whole lap of drift: " + (drift.ok ? "launched" : drift.code));
      const trial = launchTimeTrial({
        courseId: ROAD,
        onEnd: (result) => {
          log("trial finished=" + result.finished + " best=" + (result.bestLapMs == best));
        },
      });
      log(trial.ok ? "launched" : trial.code + " " + trial.message);
    } else if (event.menuId == "GTTopRoot" || event.menuId == "TopRoot") {
      if (step == 2) {
        step = 3;
        const kept = record(ROAD);
        log("record " + (kept.ok ? "ok " + kept.value.bestTimeMs : kept.code));
        log("done");
      }
    }
  });
  on("race_grid", (event) => {
    sweep = 0.0;
    finished = false;
    run = event.replay ? run : run + 1;
  });
  on("lap", (event) => {
    if (event.car == 0 && !event.replay) {
      finished = true;
      best = best == 0 || event.timeMs < best ? event.timeMs : best;
      log("run " + run + " lap " + event.lap + " valid " + event.valid);
    }
  });
  on("frame", (event) => {
    const me = car(0);
    if (event.place != "race" || !me.ok || me.value.lapTimeMs < 1000) {
      return;
    }
    if (run == 3 && step == 1) {
      step = 2;
      log("run 3 from the grid " + (me.value.lap == 1 && me.value.distance > 300.0 && me.value.distance < 1000.0));
      endRace();
    } else if (!finished) {
      sweep = sweep + 4.0;
      if (sweep < 3300.0) {
        place(0, sweep + 504.0);
      }
    }
  });
}
