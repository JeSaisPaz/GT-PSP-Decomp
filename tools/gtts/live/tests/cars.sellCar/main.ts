// cars.sellCar: on the loaded career, seen by the observer and the mod's own log.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { log } from "gtts:devtools";
import { giveCar, sellCar } from "gtts:cars";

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
      const any: Free = sellCar as unknown as Free;
      giveCar("ac_427_sc_66", 0);
      log("sell " + code(sellCar("ac_427_sc_66", 0, 1000)));
      log("wrong " + code(any("ac_427_sc_66")) + " " + code(any("ac_427_sc_66", 0, 1000000000)) + " " + code(any("no_such_car", 0)));
    }
    return { ok: true, value: null };
  });
}
