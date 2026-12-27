// time.after: rings once, when the time is over in the game's time.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { after, milliseconds } from "gtts:time";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      const from: int = milliseconds();
      after(2000, () => {
        const late: int = milliseconds() - from - 2000;
        log("rang " + (late >= -20));
      });
      const early = after(-1, () => {});
      const nothing = after(5, null as unknown as () => void);
      log((early.ok ? "ok" : early.code) + " " + (nothing.ok ? "ok" : nothing.code));
    }
  });
}
