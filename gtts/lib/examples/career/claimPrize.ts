import { claimPrize, defineChampionship, recordRoundResult } from "gtts:career";
import type { ChampionshipSpec } from "gtts:career";

export function run(): GttsExampleResult {
  const spec: ChampionshipSpec = {
    id: "prize_cup",
    title: "Prize Cup",
    rounds: [
      { id: "round_1", name: "Autumn Cup", courseId: "deep_forest", laps: 3, entryFee: 500, prize: 3000, minLicence: "bronze" },
    ],
    points: [10, 6],
    unlockId: "",
  };
  const defined = defineChampionship(spec);
  if (!defined.ok) return { ok: false, code: defined.code, message: "defineChampionship failed" };
  const early = claimPrize("prize_cup", "round_1");
  if (early.ok) return { ok: false, code: "prize_not_available", message: "prize before result must fail" };
  if (early.code !== "prize_not_available") return { ok: false, code: early.code, message: "expected prize_not_available" };
  const recorded = recordRoundResult("prize_cup", "round_1", "player", 1);
  if (!recorded.ok) return { ok: false, code: recorded.code, message: "recordRoundResult failed" };
  const paid = claimPrize("prize_cup", "round_1");
  if (!paid.ok) return { ok: false, code: paid.code, message: "claimPrize failed" };
  if (paid.value !== 3000) return { ok: false, code: "assertion_failed", message: "unexpected prize" };
  const again = claimPrize("prize_cup", "round_1");
  if (!again.ok) {
    if (again.code !== "prize_already_claimed") return { ok: false, code: again.code, message: "expected prize_already_claimed" };
    return { ok: true, value: null };
  }
  return { ok: false, code: "prize_already_claimed", message: "second claim must fail" };
}
