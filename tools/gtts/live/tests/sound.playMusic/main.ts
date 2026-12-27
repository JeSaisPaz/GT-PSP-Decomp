// sound.playMusic: the mod's own music and a track of the game take the place of the game's music.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { playMusic, tracks } from "gtts:sound";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const own = (playMusic("sounds/tone.ogg", { loop: true, fadeMs: 200, volume: 0.8 }) as any);
      const track = (tracks() as any).value[0]["track"];
      const game = (playMusic(track) as any);
      const none = (playMusic("nowhere:999") as any);
      notify("music " + own.ok + " " + game.ok + " " + none.code);
    }
    return { ok: true, value: null };
  });
}
