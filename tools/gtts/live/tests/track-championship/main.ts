// A championship with a round on a mod's track and one on a course of the game: both are driven, points and prize are
// counted over both. The runner presses cross: the round's page, its result, replay and exit, then the next round.
import { defineChampionship, openChampionship, standing } from "gtts:career";
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { car, courses, race } from "gtts:gameplay";
import { place, push } from "gtts:physics";

const RING: string = "live-track-championship:ring";
let step: int = 0;
let length: float = 0.0;
let at: float = 0.0;
let frames: int = 0;

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot" && step == 0) {
      step = 1;
      const made = defineChampionship({
        id: "both",
        name: "Both Worlds",
        rounds: [
          { courseId: RING, laps: 1, playerCarId: "s2000_99", opponents: [{ carId: "viper_gts_99", aiSkill: 50 }] },
          { courseId: "suzuka_east_ps2", laps: 1, playerCarId: "s2000_99", opponents: [{ carId: "viper_gts_99", aiSkill: 50 }] },
        ],
        points: [10, 6],
        prizes: [{ credits: 5000 }],
        onRound: (now) => {
          log("after round " + now.round + " of " + now.rounds + ": " + now.table[0].points + " points, first " + now.table[0].player);
        },
        onEnd: (now) => {
          log("won " + now.table[0].player + " points " + now.table[0].points);
          step = 2;
        },
      });
      log("defined " + (made.ok ? "" : made.message));
      const opened = openChampionship("both");
      log("opened " + (opened.ok ? "" : opened.message));
    }
    if (event.menuId == "TopRoot" && step == 2) {
      const now = standing("both");
      log("driven " + (now.ok ? now.value.round : -1) + " finished " + (now.ok && now.value.finished));
      log("done");
    }
  });
  on("race_grid", (event) => {
    const here = race();
    const all = courses();
    at = 0.0;
    if (event.replay || !here.ok || !all.ok) {
      return;
    }
    const course = all.value.find((each) => each.courseId == here.value.courseId);
    length = course ? course.lengthMetres.toFloat() : 0.0;
    log("round on " + here.value.courseId);
  });
  on("frame", (event) => {
    const now = race();
    const me = car(0);
    if (event.place != "race" || !now.ok || !me.ok || now.value.phase != "racing") {
      return;
    }
    frames = frames + 1;
    if (at == 0.0 && me.value.distance > 0.0 && me.value.distance < 300.0) {
      at = me.value.distance;  // from a grid before the line over that first: there his lap begins
    }
    if (frames % 6 == 0) {
      if (at > 0.0 && at < length - 60.0) {
        place(0, at);
        at = at + 80.0;
      } else if (me.value.speedKmh < 100.0) {
        push(0, -Math.sin(me.value.heading) * 10.0, 0.0, -Math.cos(me.value.heading) * 10.0);
      }
    }
  });
}
