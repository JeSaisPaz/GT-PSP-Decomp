// time.cancel: a cancelled timer never rings, and is cancelled once.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { after, cancel } from "gtts:time";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      const timer = after(100, () => {
        log("never");
      });
      if (timer.ok) {
        const first = cancel(timer.value);
        const second = cancel(timer.value);
        log((first.ok ? "ok" : first.code) + " " + (second.ok ? "ok" : second.code));
      }
    }
  });
}
