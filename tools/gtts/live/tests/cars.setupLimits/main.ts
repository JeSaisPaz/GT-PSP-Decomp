// cars.setupLimits: on the loaded career, seen by the observer and the mod's own log.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { log } from "gtts:devtools";
import { setupLimits } from "gtts:cars";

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
      const limits = setupLimits("r34_gtr_v_99");
      if (limits.ok) log("height " + limits.value.rideHeightFront[0] + " " + limits.value.rideHeightFront[1] + " power " + limits.value.powerPercent[1]);
      const any: Free = setupLimits as unknown as Free;
      log("wrong " + code(any(3)) + " " + code(any("no_such_car")));
    }
    return { ok: true, value: null };
  });
}
