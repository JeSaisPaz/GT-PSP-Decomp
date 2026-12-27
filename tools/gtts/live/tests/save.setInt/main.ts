// save.setInt: a whole number is stored; other values are refused.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { getInt, setInt } from "gtts:save";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const no = (setInt("n", 1.5 as any) as any);
      setInt("n", -2000000000);
      notify("int " + (getInt("n") as any).value + " " + no.code);
    }
    return { ok: true, value: null };
  });
}
