import { endRace } from "gtts:gameplay";

export function run(): GttsExampleResult {
  // Only on the track: in a menu there is nothing to end.
  const done = endRace();
  if (done.ok || done.code !== "wrong_place") {
    return { ok: false, code: "assertion_failed", message: "no race is on" };
  }
  return { ok: true, value: null };
}
