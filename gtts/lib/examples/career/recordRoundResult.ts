import { defineChampionship, recordRoundResult } from "gtts:career";
import type { ChampionshipSpec } from "gtts:career";

export function run(): GttsExampleResult {
  const spec: ChampionshipSpec = {
    id: "points_cup",
    title: "Points Cup",
    rounds: [
      { id: "round_1", name: "Autumn Cup", courseId: "deep_forest", laps: 3, entryFee: 500, prize: 3000, minLicence: "bronze" },
    ],
    points: [10, 6, 4],
    unlockId: "",
  };
  const defined = defineChampionship(spec);
  if (!defined.ok) return { ok: false, code: defined.code, message: "defineChampionship failed" };
  const first = recordRoundResult("points_cup", "round_1", "player", 1);
  if (!first.ok) return { ok: false, code: first.code, message: "recordRoundResult failed" };
  if (first.value !== 10) return { ok: false, code: "assertion_failed", message: "expected 10 points" };
  const outside = recordRoundResult("points_cup", "round_1", "rival", 5);
  if (!outside.ok) return { ok: false, code: outside.code, message: "recordRoundResult failed" };
  if (outside.value !== 0) return { ok: false, code: "assertion_failed", message: "position beyond points must award 0" };
  const bad = recordRoundResult("points_cup", "round_1", "player", 0);
  if (!bad.ok) {
    if (bad.code !== "invalid_position") return { ok: false, code: bad.code, message: "expected invalid_position" };
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_position", message: "position 0 must fail" };
}
