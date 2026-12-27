// hud.setPart: parts hide and move, all of them only hide.
import { on } from "gtts:events";
import type { EventPayload } from "gtts:events";
import { log } from "gtts:devtools";
import { setPart } from "gtts:hud";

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
    const hidden = setPart("map", { visible: false });
    const moved = setPart("position", { x: 300.0, y: 120.0 });
    const all = setPart("gear", { y: 1.0 });
    log("setPart " + hidden.ok + " " + moved.ok + " " + (all.ok ? "" : all.code));
  });
}
