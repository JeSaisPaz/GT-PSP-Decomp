import { championshipUnlocks, defineChampionship, recordRoundResult } from "gtts:career";
import type { ChampionshipSpec } from "gtts:career";

export function run(): GttsExampleResult {
  const spec: ChampionshipSpec = {
    id: "unlock_cup",
    title: "Unlock Cup",
    rounds: [
      { id: "round_1", name: "Autumn Cup", courseId: "deep_forest", laps: 3, entryFee: 500, prize: 3000, minLicence: "bronze" },
      { id: "round_2", name: "Finale", courseId: "grand_valley", laps: 5, entryFee: 750, prize: 4500, minLicence: "silver" },
    ],
    points: [10, 6],
    unlockId: "bonus_car",
  };
  const defined = defineChampionship(spec);
  if (!defined.ok) return { ok: false, code: defined.code, message: "defineChampionship failed" };
  const before = championshipUnlocks("unlock_cup");
  if (!before.ok) return { ok: false, code: before.code, message: "championshipUnlocks failed" };
  if (before.value.length !== 0) return { ok: false, code: "assertion_failed", message: "no unlock before completion" };
  const r1 = recordRoundResult("unlock_cup", "round_1", "player", 1);
  if (!r1.ok) return { ok: false, code: r1.code, message: "recordRoundResult failed" };
  const r2 = recordRoundResult("unlock_cup", "round_2", "player", 1);
  if (!r2.ok) return { ok: false, code: r2.code, message: "recordRoundResult failed" };
  const after = championshipUnlocks("unlock_cup");
  if (!after.ok) return { ok: false, code: after.code, message: "championshipUnlocks failed" };
  if (after.value.length !== 1 || after.value[0] !== "bonus_car") return { ok: false, code: "assertion_failed", message: "unlock missing" };
  const bad = championshipUnlocks("missing_cup");
  if (!bad.ok) {
    if (bad.code !== "unknown_championship") return { ok: false, code: bad.code, message: "expected unknown_championship" };
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_championship", message: "unknown championship must fail" };
}
