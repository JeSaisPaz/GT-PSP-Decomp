import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { axis, held, key, pressed, vibrate } from "gtts:input";

export function main(): void {
  on("frame", (event) => {
    if (event.place == "menu" && pressed("square")) {
      const shook = vibrate(0.5, 200);
      log(`square, ${held("square") ? "held" : "let go"}, vibration ${shook.ok}`);
      log(`F5 down: ${key("f5")}, throttle ${axis("throttle")}`);
    }
  });
}
