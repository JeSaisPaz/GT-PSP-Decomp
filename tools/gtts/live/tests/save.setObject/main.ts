// save.setObject: a map with lists is stored whole; a single value is no object.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { getObject, setObject } from "gtts:save";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const no = (setObject("a", 5 as any) as any);
      const yes = (setObject("car", { id: "ac_427_sc_66", laps: [95, 94, 93], wet: false } as any) as any);
      const car = (getObject("car") as any).value;
      notify("object " + yes.ok + " " + no.code + " " + car["id"] + " " + car["laps"][2] + " " + car["wet"]);
    }
    return { ok: true, value: null };
  });
}
