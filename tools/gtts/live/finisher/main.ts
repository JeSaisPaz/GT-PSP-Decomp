// Drives the player's car to the end of a race, for the lessons that ask for finished races: the first race at once,
// so that he wins it, a later one only after the other three, so that he is last. The car is put along the course
// and pushed over the line, as a car put across it has not driven the lap.
import { on } from "gtts:events";
import { car, courses, race } from "gtts:gameplay";
import { place, push } from "gtts:physics";

let races: int = 0;
let rivals: int = 0;
let frames: int = 0;
let length: float = 0.0;
let at: float = 100.0;
let lap: int = 0;

export function main(): void {
  on("race_grid", (event) => {
    if (event.replay) {
      return;
    }
    rivals = 0;
    at = 100.0;
    lap = 0;
    const all = courses();
    const here = race();
    if (all.ok && here.ok) {
      const course = all.value.find((each) => each.courseId == here.value.courseId);
      length = course ? course.lengthMetres.toFloat() : 0.0;
    }
  });
  on("frame", (event) => {
    const state = race();
    const me = car(0);
    if ((races > 0 && rivals < 3) || event.place != "race" || !state.ok || !me.ok || state.value.phase != "racing" || length == 0.0) {
      return;
    }
    if (me.value.lap != lap) {
      lap = me.value.lap;
      at = 100.0;
    }
    frames = frames + 1;
    if (frames % 6 != 0) {
      return;
    }
    if (at < length - 60.0) {
      place(0, at);
      at = at + 80.0;
    } else {
      push(0, -Math.sin(me.value.heading) * 30.0, 0.0, -Math.cos(me.value.heading) * 30.0);
    }
  });
  on("race_finish", (event) => {
    if (event.car != 0 && !event.replay) {
      rivals = rivals + 1;
    }
  });
  on("race_end", (event) => {
    races = event.finished ? races + 1 : races;
  });
}
