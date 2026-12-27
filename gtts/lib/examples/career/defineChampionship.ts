import { defineChampionship } from "gtts:career";
import type { Standing } from "gtts:career";
import { log } from "gtts:devtools";

function ended(standing: Standing): void {
  log(standing.table[0].name + " wins the cup");
}

export function run(): GttsExampleResult {
  const cup = defineChampionship({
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
    onEnd: ended,
  });
  if (!cup.ok) {
    return { ok: false, code: "assertion_failed", message: cup.message };
  }
  const empty = defineChampionship({ id: "empty", name: "Empty", rounds: [], points: [10], prizes: [] });
  if (empty.ok || empty.code != "invalid_championship") {
    return { ok: false, code: "assertion_failed", message: "a championship needs a round" };
  }
  return { ok: true, value: null };
}
