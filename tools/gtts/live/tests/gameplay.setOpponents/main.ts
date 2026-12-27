// gameplay.setOpponents: the next race started by hand has these cars in place of the game's.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { setOpponents } from "gtts:gameplay";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const set = setOpponents([{ carId: "s2000_99", aiSkill: 60 }, { carId: "viper_gts_99", aiSkill: 90, startDelaySeconds: 10 }]);
      const bad = setOpponents([{ carId: "no_such_car", aiSkill: 60 }]);
      if (set.ok && !bad.ok) {
        notify("test opponents unknown=" + bad.code);
      }
    }
    return { ok: true, value: null };
  });
}
