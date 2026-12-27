// sound.tracks: the game's music, with titles.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { tracks } from "gtts:sound";
import { notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const list = (tracks() as any).value as string[];
      const first = list[0] as any;
      notify("tracks " + (list.length > 3) + " " + (first["title"] != "") + " " + (first["track"] != ""));
    }
    return { ok: true, value: null };
  });
}
