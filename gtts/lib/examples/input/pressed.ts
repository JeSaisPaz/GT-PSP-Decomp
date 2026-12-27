import { on } from "gtts:events";
import { pressed } from "gtts:input";
import { log } from "gtts:devtools";

export function run(): GttsExampleResult {
  on("frame", (payload) => {
    if (payload.place === "race" && pressed("select")) {
      log("the player changed the camera");
    }
  });
  return { ok: true, value: null };
}
