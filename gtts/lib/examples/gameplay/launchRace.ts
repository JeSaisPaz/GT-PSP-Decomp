import { launchRace } from "gtts:gameplay";
import type { RaceSpec } from "gtts:gameplay";

export function run(): GttsExampleResult {
  // Two laps of Autumn Ring's reverse layout in a lent AC 427 S/C.
  const race: RaceSpec = {
    courseId: "r_autumn_ps2",
    laps: 2,
    opponents: [
      { carId: "s2000_99", aiSkill: 40 },
      { carId: "viper_gts_99", aiSkill: 80, startDelaySeconds: 5 },
      { carId: "_500_f_65", aiSkill: 0 },
    ],
    prizes: [30000, 10000, 5000],
    playerCarId: "ac_427_sc_66",
    startType: "rolling",
    assists: { tcs: 3, asm: false },
  };
  const launched = launchRace(race);
  if (!launched.ok) {
    return { ok: false, code: launched.code, message: launched.message };
  }
  const again = launchRace(race);
  if (again.ok || again.code !== "race_in_progress") {
    return { ok: false, code: "assertion_failed", message: "a second race must wait for the first" };
  }
  return { ok: true, value: null };
}
