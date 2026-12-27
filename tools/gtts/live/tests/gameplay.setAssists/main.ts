// gameplay.setAssists: the driver of the next race started by hand has these assists.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { setAssists } from "gtts:gameplay";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const set = setAssists({ tcs: 7, asm: true, steeringAssist: 1 });
      const bad = setAssists({ tcs: 11 });
      if (set.ok && !bad.ok) {
        notify("test assists 11=" + bad.code);
      }
    }
    return { ok: true, value: null };
  });
}
