// json.stringify: plain values become a text, an object of a class does not.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { stringify } from "gtts:json";

class Own {
  a: int = 1;
}

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      const r = stringify({ b: [1, 2.5, "x\n", true, null], a: { c: -7 } });
      log(r.ok ? r.value : r.code);
      const own = stringify(new Own() as unknown as string);
      log(own.ok ? own.value : own.code);
    }
  });
}
