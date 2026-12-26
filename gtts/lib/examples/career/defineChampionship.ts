import { defineChampionship } from "gtts:career";
import type { ChampionshipSpec } from "gtts:career";

export function run(): GttsExampleResult {
  const spec: ChampionshipSpec = {
    id: "club_cup",
    title: "Club Cup",
    rounds: [
      { id: "round_1", name: "Autumn Cup", courseId: "deep_forest", laps: 3, entryFee: 500, prize: 3000, minLicence: "bronze" },
      { id: "round_2", name: "Finale", courseId: "grand_valley", laps: 5, entryFee: 750, prize: 4500, minLicence: "silver" },
    ],
    points: [10, 6, 4, 2],
    unlockId: "club_cup_bonus_car",
  };
  const defined = defineChampionship(spec);
  if (!defined.ok) return { ok: false, code: defined.code, message: "defineChampionship failed" };
  const duplicate = defineChampionship(spec);
  if (!duplicate.ok) {
    if (duplicate.code !== "duplicate_championship") return { ok: false, code: duplicate.code, message: "expected duplicate_championship" };
    return { ok: true, value: null };
  }
  return { ok: false, code: "duplicate_championship", message: "duplicate championship must fail" };
}
