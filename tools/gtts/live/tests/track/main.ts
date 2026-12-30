// A mod's race track (made_track.py): in the courses both ways, a race of two laps with three opponents, its result
// and replay. The player stands on the grid, so a time limit ends the race, after the opponents have driven it.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { courses, launchRace, race as running } from "gtts:gameplay";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const all = courses();
      if (all.ok) {
        for (const course of all.value) {
          if (course.courseId == "live-track:ring" || course.courseId == "live-track:r_ring") {
            log("course " + course.courseId + " " + course.name + " " + course.surface + " " + course.lengthMetres);
          }
        }
      }
      const race = launchRace({
        courseId: "live-track:ring",
        laps: 2,
        timeLimitSeconds: 240,
        playerCarId: "s2000_99",
        opponents: [
          { carId: "s2000_99", aiSkill: 90 },
          { carId: "viper_gts_99", aiSkill: 90 },
          { carId: "r34_gtr_v_99", aiSkill: 60 },
        ],
      });
      log(race.ok ? "launched" : "refused " + race.code + " " + race.message);
    }
    return { ok: true, value: null };
  });
  on("race_grid", (event) => {
    const now = running();
    log("grid " + (now.ok ? now.value.courseId : "?") + " cars " + event.cars + " replay " + event.replay);
  });
  on("lap", (event) => {
    log("lap car " + event.car + " " + event.lap);
  });
  on("race_end", (event) => {
    log("end finished " + event.finished);
  });
}
