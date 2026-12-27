import { on } from "gtts:events";
import { log } from "gtts:devtools";

let last: string = "";

function work(label: string): void {
  log(label);
  last = label;
}

export function main(): void {
  work("first");
  on("frame", (payload) => {
    last = payload.place;
  });
}
