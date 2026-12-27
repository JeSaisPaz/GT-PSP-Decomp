// events.once: the handler runs for one menu only, however many open after it.
import { on, once } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { notify } from "gtts:ui";

let registered: boolean = false;
let ran: int = 0;

export function main(): void {
  const handler = once("menu_open", (payload: EventPayload): EventsResult<nil> => {
    ran = ran + 1;
    return { ok: true, value: null };
  });
  registered = handler.ok;
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      notify("test registered=" + registered + " ran=" + ran);
    }
    return { ok: true, value: null };
  });
}
