// cars.makers: on the loaded career, seen by the observer and the mod's own log.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { log } from "gtts:devtools";
import { makers } from "gtts:cars";

let done: boolean = false;

type Free = (a?: unknown, b?: unknown, c?: unknown) => unknown;

function code(r: unknown): string {
  const o = r as { ok: boolean; code: string };
  return o.ok ? "ok" : o.code;
}

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const all = makers();
      if (all.ok) {
        let i: int = 0;
        while (i < all.value.length) {
          const m = all.value[i];
          if (m.makerId == "nismo") log(m.name + " " + m.country);
          i = i + 1;
        }
        log("makers " + all.value.length);
      }
    }
    return { ok: true, value: null };
  });
}
