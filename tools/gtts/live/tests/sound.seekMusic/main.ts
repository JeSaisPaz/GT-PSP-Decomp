// sound.seekMusic: the music goes on from the given place.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { playMusic, seekMusic, musicStatus } from "gtts:sound";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const none = (seekMusic(1.0) as any);
      playMusic("racing:0");
      const there = (seekMusic(30.0) as any);
      const at = (musicStatus() as any).value["position"] as float;
      notify("none " + none.code + " there " + there.ok + " " + (at >= 30.0 && at < 31.0) + " bad " + (seekMusic(-1.0) as any).code);
    }
    return { ok: true, value: null };
  });
}
