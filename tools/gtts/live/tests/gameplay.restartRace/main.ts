import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { EventPayload } from "gtts:events";
import { launchRace, restartRace } from "gtts:gameplay";
import type { RaceResult } from "gtts:gameplay";
import { after } from "gtts:time";

let done: boolean = false;
let starts: int = 0;

function act(): void {
  log("restart " + restartRace().ok);
}

export function main(): void {
  on("race_go", (payload: EventPayload): void => {
    if (payload.kind == "race_go" && !payload.replay) {
      starts = starts + 1;
      log("go " + starts);
      if (starts == 1) {
        after(3000, act);
      }
    }
  });
  on("menu_open", (payload: EventPayload): void => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const early = restartRace();
      const race = launchRace({
        courseId: "suzuka_east_ps2",
        laps: 1,
        playerCarId: "s2000_99",
        opponents: [],
        onEnd: (r: RaceResult): void => {
          log("ended finished=" + r.finished + " reason=" + r.reason);
        },
      });
      if (!early.ok && race.ok) {
        log("test " + early.code);
      }
    }
  });
}
