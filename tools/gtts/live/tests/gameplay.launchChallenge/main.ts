import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { EventPayload } from "gtts:events";
import { launchChallenge } from "gtts:gameplay";
import type { RaceResult } from "gtts:gameplay";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): void => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const goal = launchChallenge({ courseId: "suzuka_east_ps2", carId: "s2000_99", goal: { kind: "overtakes", value: 1 } });
      // The game drives until START and is past 60 km/h by then: the goal is reached at once.
      const challenge = launchChallenge({
        courseId: "suzuka_east_ps2",
        carId: "s2000_99",
        startAt: 300,
        startSpeedKmh: 100,
        goal: { kind: "speed", value: 60 },
        failOn: ["wall"],
        text: "Drive faster than 60 km/h",
        onEnd: (r: RaceResult): void => {
          log("ended finished=" + r.finished + " fast=" + (r.value >= 60) + " reason=" + r.reason);
        },
      });
      if (!goal.ok && challenge.ok) {
        log("test " + goal.code);
      }
    }
  });
}
