import { on } from "gtts:events";
import { send } from "gtts:mods";
import { log } from "gtts:devtools";

export function run(): GttsExampleResult {
  on("mod_message", (payload) => {
    if (payload.name === "best_lap") {
      log(payload.from + " says " + payload.data);
    }
  });
  const sent = send("*", "best_lap", "1'23.456");
  if (!sent.ok) {
    return { ok: false, code: sent.code, message: sent.message };
  }

  const nobody = send("no-such-mod", "best_lap", "");
  if (!nobody.ok && nobody.code !== "unknown_mod") {
    return { ok: false, code: nobody.code, message: "expected unknown_mod" };
  }
  return { ok: true, value: null };
}
