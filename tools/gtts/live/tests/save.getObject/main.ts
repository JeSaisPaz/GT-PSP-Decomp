// save.getObject: what is not stored or no object says so.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { getObject, setInt, setObject } from "gtts:save";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      setInt("n", 3);
      setObject("l", [10, 20] as any);
      const l = (getObject("l") as any).value;
      notify("object " + (getObject("never") as any).code + " " + (getObject("n") as any).code + " " + l[1]);
    }
    return { ok: true, value: null };
  });
}
