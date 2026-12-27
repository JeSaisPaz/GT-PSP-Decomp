// hud.resetParts: the display is the game's own again.
import { on } from "gtts:events";
import type { EventPayload } from "gtts:events";
import { log } from "gtts:devtools";
import { resetParts, setPart } from "gtts:hud";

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
    setPart("all", { visible: false });
    log("resetParts " + resetParts().ok);
  });
}
