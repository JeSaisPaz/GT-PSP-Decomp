// sound.stopSound: a playing sound is stopped once.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { playSound, stopSound } from "gtts:sound";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const id = (playSound("sounds/tone.ogg") as any).value;
      const first = (stopSound(id) as any);
      notify("stop " + first.ok + " " + (stopSound(id) as any).code + " " + (stopSound(0) as any).code);
    }
    return { ok: true, value: null };
  });
}
