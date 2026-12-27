// career.today: day 1 is Thursday, 1 October 2009, and three days later the weekday is three further.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { advanceDay, day, today } from "gtts:career";

let done: boolean = false;

export function main(): void {
  on("menu_open", (menu: MenuOpenPayload): void => {
    if (menu.menuId != "GTTopRoot" || done) {
      return;
    }
    done = true;
    const now = day();
    const date = today();
    const later = advanceDay(3);
    const then = today();
    if (now.ok && date.ok && later.ok && then.ok) {
      const first: int = (date.value.weekday + 7 * 1000 - (now.value - 1)) % 7;
      const next: int = (then.value.weekday + 7 - date.value.weekday) % 7;
      log("first weekday " + first + ", " + next + " days on, a date " + (date.value.year >= 2009 && date.value.month <= 12 && date.value.day <= 31));
    }
  });
}
