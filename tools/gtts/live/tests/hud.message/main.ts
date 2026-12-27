// hud.message: a line of the mod during the race.
import { on } from "gtts:events";
import type { EventPayload } from "gtts:events";
import { log } from "gtts:devtools";
import { message } from "gtts:hud";

let frames: int = 0;
let done: boolean = false;

export function main(): void {
  const early = message("early");
  if (!early.ok) {
    log("start " + early.code);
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
    const said = message("live test", 2.0);
    const empty = message("");
    const long = message("a", 99.0);
    log("message " + said.ok + " " + (empty.ok ? "" : empty.code) + " " + (long.ok ? "" : long.code));
  });
}
