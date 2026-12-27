// input.axis: the d-pad steers in a menu.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { axis } from "gtts:input";

let left: boolean = false;

export function main(): void {
  on("frame", () => {
    const now: float = axis("steering");
    if (now < -0.9 && !left) {
      log("left, throttle is 0: " + (axis("throttle") == 0.0));
    }
    left = now < -0.9;
  });
}
