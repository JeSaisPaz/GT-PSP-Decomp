// sound.musicStatus: what is playing and where it stands.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { playMusic, musicStatus } from "gtts:sound";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const none = (musicStatus() as any);
      playMusic("sounds/tone.ogg");
      const s = (musicStatus() as any);
      notify("none " + none.code + " then " + s.value["track"] + " " + s.value["heard"] + " " + s.value["paused"]);
    }
    return { ok: true, value: null };
  });
}
