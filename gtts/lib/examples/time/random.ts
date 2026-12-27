import { random } from "gtts:time";
import { addCredits } from "gtts:career";

export function run(): GttsExampleResult {
  // One time in six the day begins with a present.
  if (random(1, 6) == 6) {
    addCredits(random(1, 10) * 1000);
  }
  return { ok: true, value: null };
}
