import { mods } from "gtts:mods";
import { log } from "gtts:devtools";

export function run(): GttsExampleResult {
  const all = mods();
  if (all.ok) {
    let i: int = 0;
    while (i < all.value.length) {
      log(all.value[i].name + " " + all.value[i].version);
      i = i + 1;
    }
  }
  return { ok: true, value: null };
}
