// Fixture: a mod script using gtts:gameplay's custom AI roster and direct race launcher passes the
// sandbox allow list and accesses all RaceLaunchSpec, OpponentSpec, RaceRules and AssistSettings fields.
import {
  setOpponents,
  opponents,
  clearOpponents,
  launchRace,
  lastLaunch,
  rules,
  assists,
} from "gtts:gameplay";
import type { RaceLaunchSpec, OpponentSpec } from "gtts:gameplay";

export function main(): void {
  const roster: OpponentSpec[] = [
    { carId: "mercedes_300sl_54", aiSkill: 85, startDelayMs: 0, powerPercent: 100 },
    { carId: "mercedes_190e_evo2_91", aiSkill: 88, startDelayMs: 12000, powerPercent: 105 },
  ];
  setOpponents(roster);
  const current = opponents();
  if (current.ok && current.value.length > 0) {
    const first = current.value[0];
    const _id: string = first.carId;
    const _skill: int = first.aiSkill;
    const _delay: int = first.startDelayMs;
    const _pwr: int = first.powerPercent;
  }

  const spec: RaceLaunchSpec = {
    courseId: "nurburgring",
    reverse: false,
    laps: 1,
    timeLimitSeconds: 0,
    aiDifficulty: "hard",
    startType: "staggered",
    playerStartDelayMs: 45000,
    assists: { abs: true, tcs: false, asm: false, steeringAssist: false },
    opponents: roster,
  };
  launchRace(spec);

  const launched = lastLaunch();
  if (launched.ok && launched.value != null) {
    const _c: string = launched.value.courseId;
    const _r: boolean = launched.value.reverse;
    const _l: int = launched.value.laps;
    const _t: int = launched.value.timeLimitSeconds;
    const _d: string = launched.value.aiDifficulty;
    const _s: string = launched.value.startType;
    const _p: int = launched.value.playerStartDelayMs;
    const _a: boolean = launched.value.assists.abs && launched.value.assists.tcs &&
      launched.value.assists.asm && launched.value.assists.steeringAssist;
    const _n: int = launched.value.opponents.length;
  }

  const curRules = rules();
  if (curRules.ok) {
    const _rl: int = curRules.value.lapLimit;
    const _rt: int = curRules.value.timeLimitSeconds;
    const _rd: string = curRules.value.aiDifficulty;
  }
  const curAssists = assists();
  if (curAssists.ok) {
    const _aa: boolean = curAssists.value.abs;
  }
  clearOpponents();
}
