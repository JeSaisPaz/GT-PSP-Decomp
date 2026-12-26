import { championshipRounds, defineChampionship } from "gtts:career";
import type { ChampionshipSpec } from "gtts:career";

export function run(): GttsExampleResult {
  const spec: ChampionshipSpec = {
    id: "sample_cup",
    title: "Sample Cup",
    rounds: [
      { id: "round_1", name: "Autumn Cup", courseId: "deep_forest", laps: 3, entryFee: 500, prize: 3000, minLicence: "bronze" },
    ],
    points: [10, 6],
    unlockId: "",
  };
  const defined = defineChampionship(spec);
  if (!defined.ok) return { ok: false, code: defined.code, message: "defineChampionship failed" };
  const rounds = championshipRounds("sample_cup");
  if (!rounds.ok) return { ok: false, code: rounds.code, message: "championshipRounds failed" };
  if (rounds.value.length !== 1 || rounds.value[0].id !== "round_1") return { ok: false, code: "assertion_failed", message: "unexpected rounds" };
  const bad = championshipRounds("missing_cup");
  if (!bad.ok) {
    if (bad.code !== "unknown_championship") return { ok: false, code: bad.code, message: "expected unknown_championship" };
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_championship", message: "unknown championship must fail" };
}
