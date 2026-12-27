// events.off: the removed handler never runs, its neighbour does, and a second off() is refused.
import { on, off } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { notify } from "gtts:ui";

let removed: int = 0;
let kept: int = 0;
let first: boolean = false;
let again: string = "";

export function main(): void {
  const gone = on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    removed = removed + 1;
    return { ok: true, value: null };
  });
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    kept = kept + 1;
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      notify("test off=" + first + " again=" + again + " removed=" + removed + " kept=" + (kept > 0));
    }
    return { ok: true, value: null };
  });
  if (gone.ok) {
    first = off(gone.value).ok;
    const second = off(gone.value);
    if (!second.ok) {
      again = second.code;
    }
  }
}
