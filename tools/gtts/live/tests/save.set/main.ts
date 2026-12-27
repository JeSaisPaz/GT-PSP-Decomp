// save.set: a text is stored under a key of the mod and read back; wrong values are refused.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { get, set } from "gtts:save";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const bad = (set("name", 5 as any) as any);
      const no = (set("", "x") as any);
      set("name", "Nürburgring 24h");
      const r = (get("name") as any);
      notify("set " + r.value + " " + bad.code + " " + no.code);
    }
    return { ok: true, value: null };
  });
}
