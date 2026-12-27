// input.vibrate: says when there is no controller.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { vibrate } from "gtts:input";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      const wrong = vibrate(2.0, 100);
      const none = vibrate(0.5, 100);
      log((wrong.ok ? "ok" : wrong.code) + " " + (none.ok ? "ok" : none.code));
    }
  });
}
