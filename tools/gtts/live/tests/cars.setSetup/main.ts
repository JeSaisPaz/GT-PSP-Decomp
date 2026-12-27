// cars.setSetup: on the loaded career, seen by the observer and the mod's own log.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { log } from "gtts:devtools";
import { giveCar, setup, setSetup } from "gtts:cars";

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
      giveCar("ac_427_sc_66", 0);
      const any: Free = setSetup as unknown as Free;
      log("set " + code(setSetup("ac_427_sc_66", 0, { rideHeightFront: -5, traction: 3, camberFront: 2.5, tyresFront: "R3", springFront: 7 })));
      const now = setup("ac_427_sc_66", 0);
      if (now.ok) {
        const s = now.value;
        log(s.rideHeightFront + " " + s.traction + " " + s.camberFront + " " + s.tyresFront + " " + s.springFront);
      }
      log("wrong " + code(any("ac_427_sc_66", 0, { rideHeightFront: -500 })) + " " + code(any("ac_427_sc_66", 0, { turbo: 1 })) + " " + code(any("ac_427_sc_66", 0)) + " " + code(any("ac_427_sc_66")));
    }
    return { ok: true, value: null };
  });
}
