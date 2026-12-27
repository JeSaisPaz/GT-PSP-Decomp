// events.on: a handler runs for game_start and for each menu, and an unknown event is refused.
import { on } from "gtts:events";
import type { EventName, EventPayload, EventsResult } from "gtts:events";
import { notify } from "gtts:ui";

let starts: int = 0;
let visits: int = 0;
let unknown: string = "";

function start(payload: EventPayload): EventsResult<nil> {
  starts = starts + 1;
  return { ok: true, value: null };
}

export function main(): void {
  const registered = on("game_start", start);
  const bad = on("not_an_event" as EventName, start);
  if (registered.ok && !bad.ok) {
    unknown = bad.code;
  }
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      visits = visits + 1;
      notify("test visit=" + visits + " game_start=" + starts + " unknown=" + unknown);
    }
    return { ok: true, value: null };
  });
}
