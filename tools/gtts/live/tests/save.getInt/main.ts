// save.getInt: a number that was stored comes back, a text does not count as one.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { getInt, set, setInt } from "gtts:save";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      set("t", "7");
      setInt("n", 41);
      notify("int " + ((getInt("n") as any).value + 1) + " " + (getInt("t") as any).code + " " + (getInt("x") as any).code);
    }
    return { ok: true, value: null };
  });
}
