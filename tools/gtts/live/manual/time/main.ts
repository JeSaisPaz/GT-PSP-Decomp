import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { after, cancel, clock, every, formatCredits, formatTime, milliseconds, random, randomSeed } from "gtts:time";

let started: boolean = false;
let count: int = 0;

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId != "GTTopRoot" || started) {
      return;
    }
    started = true;
    const before = milliseconds();

    randomSeed(7); // the same numbers on every PC
    log(`dice: ${random(1, 6)} ${random(1, 6)} ${random(1, 6)}`);
    log(`${formatTime(83456)} and ${formatCredits(1250000)}`);

    const now = clock();
    if (now.ok) {
      log(`the PC says it is ${now.value.year}`);
    }

    every(500, (timer) => {
      count = count + 1;
      log(`tick ${count}`);
      if (count == 3) {
        cancel(timer.timerId);
      }
    });
    after(2000, () => log(`two seconds are over: ${milliseconds() - before >= 2000}`));
  });
}
