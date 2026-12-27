// Microcar Race: one race described by a mod, started from the first visit to the main menu.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { launchRace } from "gtts:gameplay";
import { notify } from "gtts:ui";

let started: boolean = false;

// Every argument is checked: a refused race answers a code and a message.
function start(): void {
  const race = launchRace({
    courseId: "suzuka_east_ps2",
    laps: 2,
    opponents: [
      { carId: "_2cv_typea_54", aiSkill: 40 },
      { carId: "_500_f_65", aiSkill: 40 },
      { carId: "_360_58", aiSkill: 40 },
    ],
    prizes: [20000, 10000, 5000],
    playerCarId: "ac_427_sc_66",
    assists: { tcs: 8, asm: true },
  });
  if (!race.ok) {
    notify("Microcar Race: " + race.message);
  }
}

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !started) {
      started = true;
      start();
    }
    return { ok: true, value: null };
  });
}
