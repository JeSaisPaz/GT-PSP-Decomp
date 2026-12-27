// time.every: rings again and again until it is cancelled.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { cancel, every } from "gtts:time";

let done: boolean = false;
let rounds: int = 0;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      every(500, (timer) => {
        rounds = rounds + 1;
        log("round " + rounds);
        if (rounds == 3) {
          cancel(timer.timerId);
        }
      });
      const none = every(0, () => {});
      log(none.ok ? "ok" : none.code);
    }
  });
}
