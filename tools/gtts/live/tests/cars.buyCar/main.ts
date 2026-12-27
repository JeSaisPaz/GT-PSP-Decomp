// cars.buyCar: on the loaded career, seen by the observer and the mod's own log.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { log } from "gtts:devtools";
import { buyCar } from "gtts:cars";
import { credits } from "gtts:career";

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
      const any: Free = buyCar as unknown as Free;
      const before = credits();
      log("buy " + code(buyCar("ac_427_sc_66", 0, 1000)));
      const after = credits();
      if (before.ok && after.ok) log("paid " + (before.value - after.value));
      log("wrong " + code(any("ac_427_sc_66", 0, -5)) + " " + code(any("ac_427_sc_66", 0, "1")) + " " + code(any("ac_427_sc_66", 0, 999999999)) + " " + code(any(["ac_427_sc_66"])));
    }
    return { ok: true, value: null };
  });
}
