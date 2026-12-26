import { launchRace } from "gtts:gameplay";
import type { RaceLaunchSpec } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const spec: RaceLaunchSpec = {
    courseId: "nurburgring",
    reverse: false,
    laps: 1,
    timeLimitSeconds: 0,
    aiDifficulty: "hard",
    startType: "staggered",
    playerStartDelayMs: 45000,
    assists: { abs: true, tcs: false, asm: false, steeringAssist: false },
    opponents: [
      { carId: "mercedes_300sl_54", aiSkill: 85, startDelayMs: 0, powerPercent: 100 },
      { carId: "mercedes_190e_evo2_91", aiSkill: 85, startDelayMs: 12000, powerPercent: 100 },
    ],
  };
  const launched = launchRace(spec);
  if (!launched.ok) {
    return { ok: false, code: launched.code, message: "launchRace failed" };
  }

  const again = launchRace(spec);
  if (!again.ok) {
    if (again.code !== "race_in_progress") {
      return { ok: false, code: again.code, message: "expected race_in_progress" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "race_in_progress", message: "second launch while in countdown must fail" };
}
