import { info } from "gtts:mods";
import { log } from "gtts:devtools";

export function run(): GttsExampleResult {
  const me = info();
  if (!me.ok) {
    return { ok: false, code: me.code, message: "unavailable" };
  }
  log(me.value.name + " " + me.value.version + " on GT Beyond " + me.value.gameVersion);
  return { ok: true, value: null };
}
