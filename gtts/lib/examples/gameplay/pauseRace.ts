import { pauseRace } from "gtts:gameplay";

export function run(): GttsExampleResult {
  // Only on the track: in a menu there is nothing to pause.
  const paused = pauseRace(true);
  if (paused.ok || paused.code !== "wrong_place") {
    return { ok: false, code: "assertion_failed", message: "no race is on" };
  }
  return { ok: true, value: null };
}
