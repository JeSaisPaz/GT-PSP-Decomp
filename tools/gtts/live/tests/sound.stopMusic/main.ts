// sound.stopMusic: the game's music comes back.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { playMusic, stopMusic } from "gtts:sound";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      playMusic("sounds/tone.ogg");
      const first = (stopMusic(100) as any);
      notify("music " + first.ok + " " + (stopMusic() as any).ok);
    }
    return { ok: true, value: null };
  });
}
