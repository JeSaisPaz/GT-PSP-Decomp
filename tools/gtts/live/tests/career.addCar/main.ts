// career.addCar: the game's own garage holds one AC 427 more afterwards.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { addCar } from "gtts:career";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      // A label the game has no car for, and none at all, add nothing and stop nothing.
      const missing: Record<string, string> = {};
      const unknown = addCar("no_such_car");
      const none = addCar(missing["car"]);
      const added = addCar("ac_427_sc_66");
      if (added.ok && !unknown.ok && !none.ok) {
        notify("test added " + unknown.code + " " + none.code);
      }
    }
    return { ok: true, value: null };
  });
}
