// input.held: true as long as the button is down.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { held } from "gtts:input";

let frames: int = 0;

export function main(): void {
  on("frame", () => {
    frames = held("left") ? frames + 1 : 0;
    if (frames == 4) {
      log("left is down");
    }
    if (held("nothing" as unknown as "left")) {
      log("never");
    }
  });
}
