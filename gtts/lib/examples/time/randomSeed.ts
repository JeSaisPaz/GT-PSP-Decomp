import { random, randomSeed } from "gtts:time";
import { day } from "gtts:career";

export function run(): GttsExampleResult {
  // The challenge of the day: the same for everybody on the same day.
  const today = day();
  const seeded = randomSeed(today.ok ? today.value : 0);
  if (!seeded.ok) {
    return { ok: false, code: seeded.code, message: seeded.message };
  }
  const bad = randomSeed("today" as unknown as int);
  if (!bad.ok && bad.code !== "invalid_value") {
    return { ok: false, code: bad.code, message: "expected invalid_value" };
  }
  const laps: int = random(2, 5);
  return laps >= 2 && laps <= 5 ? { ok: true, value: null } : { ok: false, code: "assertion_failed", message: "out of range" };
}
