import { history } from "gtts:career";
import { log } from "gtts:devtools";

export function run(): GttsExampleResult {
  const entries = history(3);
  if (!entries.ok && entries.code != "unavailable" && entries.code != "wrong_place") {
    return { ok: false, code: entries.code, message: entries.message };
  }
  if (entries.ok) {
    for (let i = 0; i < entries.value.length; i++) {
      log("Day " + entries.value[i].day + ": " + entries.value[i].text);
    }
  }
  return { ok: true, value: null };
}
