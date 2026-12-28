// Built by the compiler of 0.3.0 and never again: it left out the end of a function whose last line is a conditional return.
import { on } from "gtts:events";

export function main(): void {
  let laps: int = 0;
  on("lap", (): void => {
    laps = laps + 1;
    if (laps > 3) return;
  });
}
