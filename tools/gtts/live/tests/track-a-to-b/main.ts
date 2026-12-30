// A mod's track from A to B with two times of day: one lap only, opponents that stand still after the finish, one that
// is held on the way and put back, one thrown through the air that comes home all the same; the race ends, its replay runs.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { car, courses, launchRace } from "gtts:gameplay";
import { place, push } from "gtts:physics";

const ROAD: string = "live-track-a-to-b:road";
let started: boolean = false;
let running: boolean = false;
let replayed: boolean = false;
let thrown: boolean = false;
let home: int = 0;
let since: float = 0.0;
let held: boolean = false;
let free: boolean = false;
let waited: float = 0.0;
let standingChecked: boolean = false;
let at: float = 0.0;

function launch(laps: int, timeOfDay: string): void {
  const race = launchRace({
    courseId: ROAD,
    laps: laps,
    timeOfDay: timeOfDay,
    playerCarId: "s2000_99",
    opponents: [
      { carId: "s2000_99", aiSkill: 90 },
      { carId: "viper_gts_99", aiSkill: 90 },
      { carId: "r34_gtr_v_99", aiSkill: 60 },
    ],
  });
  log("laps " + laps + " at " + timeOfDay + ": " + (race.ok ? "launched" : race.code));
}

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "QuickArcadeRoot" && replayed) {
      log("done");
    }
    if (event.menuId == "GTTopRoot" && !started) {
      started = true;
      const all = courses();
      if (all.ok) {
        for (const course of all.value) {
          if (course.courseId == ROAD) {
            log("times " + course.timesOfDay.map((time) => time.id + " " + time.name).join(", "));
          }
        }
      }
      launch(3, "t1");
      launch(1, "t2");
      launch(1, "t1");
    }
  });
  on("race_grid", (event) => {
    if (event.replay) {
      log("replay cars " + event.cars);
      replayed = true;
      return;
    }
    running = true;
    thrown = false;
    home = 0;
    since = 0.0;
    held = false;
    free = false;
    waited = 0.0;
    standingChecked = false;
    at = 500.0;
    log("grid cars " + event.cars);
  });
  on("race_finish", (event) => {
    if (event.replay) {
      return;
    }
    if (event.car == 0) {
      log("player finished place " + event.position);
      return;
    }
    home = home + 1;
    if (home == 3) {
      log("all opponents home");
    }
  });
  on("frame", (event) => {
    if (event.place != "race" || !running) {
      return;
    }
    const third = car(3);
    if (!third.ok || third.value.lapTimeMs <= 0) {
      return;
    }
    const second = car(2);
    if (!thrown && second.ok && second.value.distance > 900.0) {
      thrown = true;
      log("throwing car 2");
      const heading = second.value.heading;
      push(2, Math.cos(heading) * 60.0, 40.0, -Math.sin(heading) * 60.0);
    }
    if (!held && third.value.distance > 1000.0) {
      held = true;
      log("holding car 3");
      place(3, 1000.0);
    } else if (held && !free) {
      since = since + event.deltaMs;
      if (third.value.distance > 1015.0) {
        free = true;
        log("car 3 is free");
      } else if (since > 1000.0) {
        since = 0.0;
        place(3, 1000.0);
      }
    }
    if (home < 3) {
      return;
    }
    if (waited < 65000.0) {
      waited = waited + event.deltaMs;
      if (waited >= 65000.0 && !standingChecked) {
        standingChecked = true;
        let standing: int = 0;
        for (let i: int = 1; i < 4; i++) {
          const other = car(i);
          if (other.ok && other.value.speedKmh < 1.0 && other.value.distance > 150.0 && other.value.distance < 390.0) {
            standing = standing + 1;
          }
        }
        log("behind the finish stand " + standing);
      }
      return;
    }
    // The game follows a car along the road only by steps.
    if (at < 3000.0) {
      at = at + 2.0;
      place(0, at);
      return;
    }
    const me = car(0);
    if (me.ok && me.value.speedKmh < 100.0) {
      push(0, -Math.sin(me.value.heading) * 2.0, 0.0, -Math.cos(me.value.heading) * 2.0);
    }
  });
  on("race_end", (event) => {
    running = false;
    log("end finished " + event.finished);
  });
}
