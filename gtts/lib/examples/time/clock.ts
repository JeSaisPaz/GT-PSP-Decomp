import { clock } from "gtts:time";
import { notify } from "gtts:ui";

export function run(): GttsExampleResult {
  const now = clock();
  if (now.ok && now.value.hour >= 23) {
    notify("It is late. One more race?");
  }
  return { ok: true, value: null };
}
