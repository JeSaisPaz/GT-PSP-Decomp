// save.keys: the mod's own keys, sorted.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { keys, set, setInt } from "gtts:save";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      set("b", "2");
      setInt("a", 1);
      const k = (keys() as any).value as string[];
      notify("keys " + k.length + " " + k[0] + " " + k[1]);
    }
    return { ok: true, value: null };
  });
}
