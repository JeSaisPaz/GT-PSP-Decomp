// gameplay.launchRace: the race page opens with the race as it was described; the lent car stays out of the garage.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { launchRace } from "gtts:gameplay";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const bad = launchRace({ courseId: "no_such_course", laps: 1, opponents: [] });
      const race = launchRace({
        courseId: "r_autumn_ps2",
        laps: 2,
        opponents: [
          { carId: "s2000_99", aiSkill: 40 },
          { carId: "viper_gts_99", aiSkill: 80, startDelaySeconds: 5 },
        ],
        prizes: [30000],
        playerCarId: "ac_427_sc_66",
        startType: "rolling",
        timeLimitSeconds: 300,
        assists: { tcs: 3, asm: true },
      });
      if (!bad.ok && race.ok) {
        notify("test launched unknown=" + bad.code);
      }
    }
    return { ok: true, value: null };
  });
}
