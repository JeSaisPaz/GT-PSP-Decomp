import { defineChampionship, resetChampionship } from "gtts:career";

export function run(): GttsExampleResult {
  defineChampionship({
    id: "short-cup",
    name: "Short Cup",
    rounds: [
      { courseId: "suzuka_east_ps2", laps: 1, opponents: [{ carId: "s2000_99", aiSkill: 40 }] },
      { courseId: "r_autumn_ps2", laps: 1, opponents: [{ carId: "s2000_99", aiSkill: 60 }] },
    ],
    points: [10, 6],
    prizes: [{ credits: 50000, carId: "ac_427_sc_66" }, { credits: 10000 }],
    drivers: ["A. Rossi"],
    entryFee: 5000,
    allowed: { maxPowerPs: 300 },
    repeat: "always",
  });
  const result = resetChampionship("short-cup");
  if (!result.ok && result.code == "unknown_championship") {
    return { ok: false, code: "assertion_failed", message: result.message };
  }
  return { ok: true, value: null };
}
