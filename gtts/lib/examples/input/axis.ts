import { on } from "gtts:events";
import { axis } from "gtts:input";
import { log } from "gtts:devtools";

let braked: float = 0.0;

export function run(): GttsExampleResult {
  on("frame", (payload) => {
    if (payload.place === "race" && axis("brake") > 0.5) {
      braked = braked + payload.deltaMs;
    }
  });
  on("race_end", () => {
    log("on the brakes for " + braked + " ms");
    braked = 0.0;
  });
  return { ok: true, value: null };
}
