import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { car, courses, race } from "gtts:gameplay";

let told: boolean = false;
let places: int = 0;

export function main(): void {
  on("race_grid", (event) => {
    log(`${event.cars} cars, laps: ${event.laps}${event.replay ? " (replay)" : ""}`);
    told = false;
    const all = courses();
    const here = race();
    if (all.ok && here.ok) {
      const course = all.value.find((each) => each.courseId == here.value.courseId);
      if (course) {
        log(`${course.name}: ${course.lengthMetres} m, ${course.surface}`);
      }
    }
  });

  on("frame", (event) => {
    if (event.place != "race" || told) {
      return;
    }
    const state = race();
    const me = car(0);
    if (state.ok && me.ok && state.value.phase == "racing") {
      told = true;
      log(`you are place ${me.value.position} of ${state.value.cars} in a ${me.value.name}`);
    }
  });

  on("overtake", (event) => {
    if (event.car == 0 && places < 3) {
      places = places + 1;
      log(`place ${event.from} -> ${event.to}`);
    }
  });
  on("lap", (event) => log(`car ${event.car}: lap ${event.lap} in ${event.timeMs} ms`));
  on("race_pause", (event) => log(event.paused ? "paused" : "resumed"));
  on("race_end", (event) => log(event.finished ? `finished, place ${event.position}` : "left the race"));
}
