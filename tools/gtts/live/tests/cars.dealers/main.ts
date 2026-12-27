// cars.dealers: on the loaded career, seen by the observer and the mod's own log.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { log } from "gtts:devtools";
import { dealers } from "gtts:cars";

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
      const today = dealers();
      if (today.ok) log(today.value.join(" "));
      const any: Free = dealers as unknown as Free;
      log("wrong " + code(any(0)) + " " + code(any(-3)) + " " + code(any("x")));
    }
    return { ok: true, value: null };
  });
}
