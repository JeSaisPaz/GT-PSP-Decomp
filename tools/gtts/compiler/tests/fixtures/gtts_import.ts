import { on } from "gtts:events";
import { mark } from "gtts:devtools";

let last: string = "";

function work(label: string): void {
  mark(label);
  last = mark("second") as unknown as string;
}

export function main(): void {
  work("first");
  on("frame", () => {
    last = mark("callback") as unknown as string;
    return null as never;
  });
}
