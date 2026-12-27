import { launchChallenge } from "gtts:gameplay";
import type { RaceResult } from "gtts:gameplay";
import { notify } from "gtts:ui";

export function run(): GttsExampleResult {
  // Stop within 20 metres, 300 metres past the line, without touching a wall.
  const launched = launchChallenge({
    courseId: "suzuka_east_ps2",
    carId: "s2000_99",
    finishAt: 300,
    goal: { kind: "stop_in_zone", value: 20 },
    failOn: ["wall", "off_track"],
    text: "Stop in the zone!",
    onEnd: (result: RaceResult): void => {
      notify(result.finished ? "Well stopped." : "Failed: " + result.reason);
    },
  });
  // Before the first menu, as at game_start, nothing can start.
  if (!launched.ok && launched.code === "unavailable") {
    return { ok: true, value: null };
  }
  if (!launched.ok) {
    return { ok: false, code: launched.code, message: launched.message };
  }
  const goalless = launchChallenge({ courseId: "suzuka_east_ps2", goal: { kind: "overtakes", value: 2 } });
  if (goalless.ok) {
    return { ok: false, code: "assertion_failed", message: "nobody to overtake" };
  }
  return { ok: true, value: null };
}
