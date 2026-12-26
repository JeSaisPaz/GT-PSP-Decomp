// Every race pays twice: what a race paid is paid again when it ends.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { addCredits } from "gtts:career";

export function main(): void {
  on("race_end", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "race_end" && payload.prize > 0) {
      addCredits(payload.prize);
    }
    return { ok: true, value: null };
  });
}
