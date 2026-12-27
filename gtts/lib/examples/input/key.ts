import { on } from "gtts:events";
import { key } from "gtts:input";
import { log } from "gtts:devtools";

let down: boolean = false;

export function run(): GttsExampleResult {
  on("frame", () => {
    const now: boolean = key("f5");
    if (now && !down) {
      log("F5");
    }
    down = now;
  });
  return { ok: true, value: null };
}
