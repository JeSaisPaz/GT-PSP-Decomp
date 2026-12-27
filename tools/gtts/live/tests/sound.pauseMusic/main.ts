// sound.pauseMusic: the mod's music holds and goes on.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { playMusic, pauseMusic, musicStatus } from "gtts:sound";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const none = (pauseMusic(true) as any);
      playMusic("sounds/tone.ogg");
      const held = (pauseMusic(true) as any);
      const s = (musicStatus() as any);
      notify("none " + none.code + " held " + held.ok + " " + s.value["paused"] + " on " + (pauseMusic(false) as any).ok);
    }
    return { ok: true, value: null };
  });
}
