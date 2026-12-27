import { playerName } from "gtts:career";
import { log } from "gtts:devtools";

export function run(): GttsExampleResult {
  const name = playerName();
  if (name.ok) {
    log("Hello " + name.value);
  }
  return { ok: true, value: null };
}
