import { championshipStandings, defineChampionship, recordRoundResult } from "gtts:career";
import type { ChampionshipSpec } from "gtts:career";

export function run(): GttsExampleResult {
  const spec: ChampionshipSpec = {
    id: "standings_cup",
    title: "Standings Cup",
    rounds: [
      { id: "round_1", name: "Autumn Cup", courseId: "deep_forest", laps: 3, entryFee: 500, prize: 3000, minLicence: "bronze" },
    ],
    points: [10, 6, 4],
    unlockId: "",
  };
  const defined = defineChampionship(spec);
  if (!defined.ok) return { ok: false, code: defined.code, message: "defineChampionship failed" };
  const a = recordRoundResult("standings_cup", "round_1", "alice", 1);
  if (!a.ok) return { ok: false, code: a.code, message: "recordRoundResult failed" };
  const b = recordRoundResult("standings_cup", "round_1", "bob", 2);
  if (!b.ok) return { ok: false, code: b.code, message: "recordRoundResult failed" };
  const table = championshipStandings("standings_cup");
  if (!table.ok) return { ok: false, code: table.code, message: "championshipStandings failed" };
  if (table.value.length !== 2 || table.value[0].entrantId !== "alice" || table.value[0].points !== 10 || table.value[1].entrantId !== "bob") {
    return { ok: false, code: "assertion_failed", message: "unexpected standings order" };
  }
  const bad = championshipStandings("missing_cup");
  if (!bad.ok) {
    if (bad.code !== "unknown_championship") return { ok: false, code: bad.code, message: "expected unknown_championship" };
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_championship", message: "unknown championship must fail" };
}
