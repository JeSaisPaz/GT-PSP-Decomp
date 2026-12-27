// gameplay.opponents: it reads the opponents waiting for the next race, which has them.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { opponents, setOpponents } from "gtts:gameplay";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      setOpponents([{ carId: "s2000_99", aiSkill: 60 }]);
      const waiting = opponents();
      if (waiting.ok) {
        const first = waiting.value[0];
        notify("test opponents " + waiting.value.length + " " + first.carId + " " + first.aiSkill + " " + first.startDelaySeconds);
      }
    }
    return { ok: true, value: null };
  });
}
