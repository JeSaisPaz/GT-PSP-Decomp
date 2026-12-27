// gameplay.setLapLimit: the next race started by hand has the laps; the one after would not.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { setLapLimit } from "gtts:gameplay";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const set = setLapLimit(7);
      const bad = setLapLimit(100);
      if (set.ok && !bad.ok) {
        notify("test laps 100=" + bad.code);
      }
    }
    return { ok: true, value: null };
  });
}
