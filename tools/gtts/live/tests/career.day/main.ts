// career.day: the day it answers is the one the game holds.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { day } from "gtts:career";
import { notify } from "gtts:ui";

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      const today = day();
      if (today.ok) {
        notify("test day=" + today.value);
      }
    }
    return { ok: true, value: null };
  });
}
