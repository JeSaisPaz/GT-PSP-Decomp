// cars.cars: on the loaded career, seen by the observer and the mod's own log.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { log } from "gtts:devtools";
import { cars } from "gtts:cars";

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
      const fast = cars({ maker: "tvr", minPowerPs: 800 });
      if (fast.ok) log("tvr " + fast.value.length + " " + fast.value[0]);
      const any: Free = cars as unknown as Free;
      log("wrong " + code(any(1)) + " " + code(any({ maker: 1 })) + " " + code(any({ minPowerPs: "a" })));
    }
    return { ok: true, value: null };
  });
}
