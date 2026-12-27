// gameplay.car: the player's car stands on the grid, and there is no car 99.
import { on } from "gtts:events";
import type { EventPayload } from "gtts:events";
import { log } from "gtts:devtools";
import { car } from "gtts:gameplay";

let frames: int = 0;
let done: boolean = false;

export function main(): void {
  on("frame", (e: EventPayload): void => {
    if (e.kind != "frame" || e.place != "race" || done) {
      return;
    }
    frames = frames + 1;
    if (frames < 600) {
      return;
    }
    done = true;
    const me = car(0);
    const far = car(99);
    if (me.ok) {
      log("car " + me.value.carId + " P" + me.value.position + " lap=" + me.value.lap + " gear=" + me.value.gear + " off=" + me.value.offTrack + " " + (far.ok ? "" : far.code));
    }
  });
}
