// json.parse: the kinds of values, and what is no JSON.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { parse } from "gtts:json";

interface Data {
  readonly name: string;
  readonly laps: readonly int[];
  readonly half: float;
  readonly deep: { readonly on: boolean };
}

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      const r = parse("{\"name\":\"\\u00e4 \\\"q\\\"\",\"laps\":[1,2,3],\"half\":0.5,\"deep\":{\"on\":true}}");
      if (r.ok) {
        const d = r.value as unknown as Data;
        log(d.name + " " + d.laps.length + " " + (d.laps[0] + d.laps[2]) + " " + (d.half * 4 == 2.0) + " " + d.deep.on);
      }
      const open = parse("{\"a\":");
      const none = parse(5 as unknown as string);
      log((open.ok ? "ok" : open.code) + " " + (none.ok ? "ok" : none.code));
    }
  });
}
