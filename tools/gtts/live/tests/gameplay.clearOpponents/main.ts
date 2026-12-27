// gameplay.clearOpponents: the next race started by hand has the four cars the game picks.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { clearOpponents, opponents, setOpponents } from "gtts:gameplay";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      setOpponents([{ carId: "s2000_99", aiSkill: 60 }]);
      const cleared = clearOpponents();
      const waiting = opponents();
      if (cleared.ok && waiting.ok) {
        notify("test opponents " + waiting.value.length);
      }
    }
    return { ok: true, value: null };
  });
}
