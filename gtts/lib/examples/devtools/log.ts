import { log } from "gtts:devtools";

export function run(): GttsExampleResult {
  log("the mod is ready");
  return { ok: true, value: null };
}
