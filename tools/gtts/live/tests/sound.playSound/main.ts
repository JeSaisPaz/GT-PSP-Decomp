// sound.playSound: a sound of the mod and one of the game play; unknown names are refused.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { playSound } from "gtts:sound";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const own = (playSound("sounds/tone.ogg", 0.5) as any);
      const game = (playSound("ok") as any);
      const none = (playSound("sounds/none.ogg") as any);
      const far = (playSound("sounds/../mod.toml.ogg") as any);
      notify("sound " + own.ok + " " + (own.value > 0) + " " + game.ok + " " + none.code + " " + far.code);
    }
    return { ok: true, value: null };
  });
}
