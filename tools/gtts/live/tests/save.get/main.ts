// save.get: what is not stored, or is of another kind, says so.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { get, set, setInt } from "gtts:save";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const none = (get("never") as any);
      setInt("n", 1);
      const other = (get("n") as any);
      set("t", "hello");
      notify("get " + none.code + " " + other.code + " " + (get("t") as any).value);
    }
    return { ok: true, value: null };
  });
}
