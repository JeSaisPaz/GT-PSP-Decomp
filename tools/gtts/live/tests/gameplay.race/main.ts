// gameplay.race: the race that runs, and none in the menus.
import { on } from "gtts:events";
import type { EventPayload } from "gtts:events";
import { log } from "gtts:devtools";
import { race } from "gtts:gameplay";

let frames: int = 0;
let done: boolean = false;

export function main(): void {
  const none = race();
  if (!none.ok) {
    log("start " + none.code);
  }
  on("frame", (e: EventPayload): void => {
    if (e.kind != "frame" || e.place != "race" || done) {
      return;
    }
    frames = frames + 1;
    if (frames < 600) {
      return;
    }
    done = true;
    const now = race();
    if (now.ok) {
      const r = now.value;
      log("race " + r.courseId + " lap=" + r.lap + "/" + r.laps + " cars=" + r.cars + " " + r.phase + " replay=" + r.replay);
    }
  });
}
