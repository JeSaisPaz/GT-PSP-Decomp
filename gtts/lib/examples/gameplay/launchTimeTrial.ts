import { launchTimeTrial } from "gtts:gameplay";
import type { RaceResult } from "gtts:gameplay";
import { notify } from "gtts:ui";

export function run(): GttsExampleResult {
  const launched = launchTimeTrial({
    courseId: "suzuka_east_ps2",
    carId: "s2000_99",
    onEnd: (result: RaceResult): void => {
      if (result.finished) {
        notify("Best lap: " + result.bestLapMs + " ms");
      }
    },
  });
  // Before the first menu, as at game_start, nothing can start.
  if (!launched.ok && launched.code === "unavailable") {
    return { ok: true, value: null };
  }
  if (!launched.ok) {
    return { ok: false, code: launched.code, message: launched.message };
  }
  return { ok: true, value: null };
}
