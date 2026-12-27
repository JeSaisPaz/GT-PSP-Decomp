import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { EventPayload } from "gtts:events";
import { launchRace, pauseRace, race } from "gtts:gameplay";
import type { RaceResult } from "gtts:gameplay";
import { after } from "gtts:time";

let done: boolean = false;
let starts: int = 0;

// Timers stand still while the race does: how long it stood shows in the game's own clock of the race.
let frames: int = 0;
let paused: boolean = false;
let timeMs: int = 0;

function clock(): int {
  const r = race();
  return r.ok ? r.value.timeMs : -1;
}

function act(): void {
  timeMs = clock();
  log("pause " + pauseRace(true).ok);
  paused = true;
}

export function main(): void {
  on("frame", (): void => {
    if (paused) {
      frames = frames + 1;
      if (frames == 120) {
        log("stood " + (clock() == timeMs) + " go on " + pauseRace(false).ok);
      } else if (frames == 240) {
        paused = false;
        log("runs " + (clock() > timeMs));
      }
    }
  });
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
      const early = pauseRace(true);
      const launched = launchRace({
        courseId: "suzuka_east_ps2",
        laps: 1,
        playerCarId: "s2000_99",
        opponents: [],
        onEnd: (r: RaceResult): void => {
          log("ended finished=" + r.finished + " reason=" + r.reason);
        },
      });
      if (!early.ok && launched.ok) {
        log("test " + early.code);
      }
    }
  });
}
