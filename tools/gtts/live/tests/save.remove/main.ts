// save.remove: a removed key is gone.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { get, remove, set } from "gtts:save";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      set("k", "v");
      const first = (remove("k") as any);
      notify("remove " + first.ok + " " + (remove("k") as any).code + " " + (get("k") as any).code);
    }
    return { ok: true, value: null };
  });
}
