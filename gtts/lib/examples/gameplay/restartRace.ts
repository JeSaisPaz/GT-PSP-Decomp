import { restartRace } from "gtts:gameplay";

export function run(): GttsExampleResult {
  // Only on the track: in a menu there is nothing to start again.
  const done = restartRace();
  if (done.ok || done.code !== "wrong_place") {
    return { ok: false, code: "assertion_failed", message: "no race is on" };
  }
  return { ok: true, value: null };
}
