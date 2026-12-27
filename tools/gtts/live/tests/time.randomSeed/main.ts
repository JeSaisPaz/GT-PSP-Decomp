// time.randomSeed: the same seed gives the same numbers, on every PC.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { random, randomSeed } from "gtts:time";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      randomSeed(5);
      log(random(1, 1000) + " " + random(1, 1000) + " " + random(1, 1000));
      randomSeed(5);
      log(random(1, 1000) + " " + random(1, 1000) + " " + random(1, 1000));
      const wrong = randomSeed("5" as unknown as int);
      log(wrong.ok ? "ok" : wrong.code);
    }
  });
}
