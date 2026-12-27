import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { launchRace } from "gtts:gameplay";
import { setScene } from "gtts:scene";

let done: boolean = false;
let frames: int = -1;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      launchRace({ courseId: "suzuka_east_ps2", laps: 1, opponents: [{ carId: "s2000_99", aiSkill: 40 }], playerCarId: "ac_427_sc_66" });
    }
    return { ok: true, value: null };
  });
  on("race_start", (payload: EventPayload): EventsResult<nil> => {
    frames = 0;
    return { ok: true, value: null };
  });
  // The cars drive off about 1000 frames after the race screen opens.
  on("frame", (payload: EventPayload): EventsResult<nil> => {
    if (frames >= 0) {
      frames = frames + 1;
      if (frames == 1400) {
        const no = setScene({ fog: "red" });
        const nothing = setScene({});
        if (!no.ok && no.code == "invalid_value" && !nothing.ok) {
          setScene({ fog: "#b8bcc4", fogStart: 0, fogEnd: 120, sky: "#ff4020" });
        }
      }
    }
    return { ok: true, value: null };
  });
}
