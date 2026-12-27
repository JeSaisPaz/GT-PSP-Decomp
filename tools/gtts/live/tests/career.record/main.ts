// career.record: every course of the game answers with a rank.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { record } from "gtts:career";
import { courses } from "gtts:gameplay";

let done: boolean = false;

export function main(): void {
  on("menu_open", (menu: MenuOpenPayload): void => {
    if (menu.menuId != "GTTopRoot" || done) {
      return;
    }
    done = true;
    const all = courses();
    let count: int = 0;
    if (all.ok) {
      for (let i = 0; i < all.value.length; i++) {
        const best = record(all.value[i].courseId);
        if (best.ok && "SABCD".indexOf(best.value.rank) >= 0 && best.value.bestTimeMs >= 0) {
          count++;
        }
      }
      const none = record("moon");
      log("all " + (count == all.value.length) + ", " + (none.ok ? "moon" : none.code));
    }
  });
}
