// time.clock: the date of the PC.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { clock } from "gtts:time";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      const r = clock();
      if (r.ok) {
        const c = r.value;
        log((c.year > 2025) + " " + (c.month >= 1 && c.month <= 12) + " " + (c.day >= 1 && c.day <= 31) + " " + (c.hour < 24 && c.minute < 60 && c.second < 61 && c.weekday < 7));
      }
    }
  });
}
