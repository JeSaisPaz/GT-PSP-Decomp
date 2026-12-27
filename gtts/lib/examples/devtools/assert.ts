import { assert } from "gtts:devtools";
import { credits } from "gtts:career";

export function run(): GttsExampleResult {
  const balance = credits();
  assert(!balance.ok || balance.value >= 0, "the balance is negative");
  return { ok: true, value: null };
}
