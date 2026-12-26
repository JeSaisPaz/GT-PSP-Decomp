// gtts:gameplay_state inside the game's script VM (built with `--module gtts:gameplay_state`).
// Holds validated session rules, assist switches, custom AI opponent roster and last race launch
// specification as real Adhoc class instances so mod scripts read fields via ATTRIBUTE_EVAL.

class GameplayResult {
  ok: boolean = true;
  value: unknown = null;
  code: string = "";
  message: string = "";
}

class RaceRules {
  lapLimit: int = 3;
  timeLimitSeconds: int = 0;
  aiDifficulty: string = "normal";
}

class AssistSettings {
  abs: boolean = true;
  tcs: boolean = true;
  asm: boolean = false;
  steeringAssist: boolean = false;
}

class Opponent {
  carId: string = "";
  aiSkill: int = 50;
  startDelayMs: int = 0;
  powerPercent: int = 100;
}

class RaceLaunch {
  courseId: string = "";
  reverse: boolean = false;
  laps: int = 3;
  timeLimitSeconds: int = 0;
  aiDifficulty: string = "normal";
  startType: string = "standing";
  playerStartDelayMs: int = 0;
  assists: AssistSettings = new AssistSettings();
  opponents: Opponent[] = [];
}

let currentPhase: string = "racing";
let lapLimit: int = 3;
let timeLimitSeconds: int = 0;
let aiDifficulty: string = "normal";
let assistAbs: boolean = true;
let assistTcs: boolean = true;
let assistAsm: boolean = false;
let assistSteering: boolean = false;
let activeOpponents: Opponent[] = [];
let recentLaunch: RaceLaunch | nil = null;

export function ok(value: unknown): GameplayResult {
  const r: GameplayResult = new GameplayResult();
  r.value = value;
  return r;
}

export function fail(code: string, message: string): GameplayResult {
  const r: GameplayResult = new GameplayResult();
  r.ok = false;
  r.code = code;
  r.message = message;
  return r;
}

export function setPhase(phase: string): void {
  currentPhase = phase;
}

export function racePhase(): GameplayResult {
  return ok(currentPhase);
}

export function rules(): GameplayResult {
  const snapshot: RaceRules = new RaceRules();
  snapshot.lapLimit = lapLimit;
  snapshot.timeLimitSeconds = timeLimitSeconds;
  snapshot.aiDifficulty = aiDifficulty;
  return ok(snapshot);
}

export function setLapLimit(laps: int): GameplayResult {
  if (laps < 1 || laps > 99) {
    return fail("invalid_laps", "lap limit must be 1..99");
  }
  lapLimit = laps;
  return ok(null);
}

export function setTimeLimit(seconds: int): GameplayResult {
  if (seconds < 0 || seconds > 3600) {
    return fail("invalid_time_limit", "time limit must be 0..3600");
  }
  timeLimitSeconds = seconds;
  return ok(null);
}

export function setAiDifficulty(level: string): GameplayResult {
  if (level != "easy" && level != "normal" && level != "hard") {
    return fail("invalid_difficulty", "invalid AI difficulty");
  }
  aiDifficulty = level;
  return ok(null);
}

function cloneAssists(): AssistSettings {
  const a: AssistSettings = new AssistSettings();
  a.abs = assistAbs;
  a.tcs = assistTcs;
  a.asm = assistAsm;
  a.steeringAssist = assistSteering;
  return a;
}

export function assists(): GameplayResult {
  return ok(cloneAssists());
}

export function setAssists(settings: { [key: string]: unknown } | nil): GameplayResult {
  if (settings != null) {
    assistAbs = settings["abs"] != false;
    assistTcs = settings["tcs"] != false;
    assistAsm = settings["asm"] == true;
    assistSteering = settings["steeringAssist"] == true;
  }
  return ok(null);
}

function cloneOpponentList(src: Opponent[]): Opponent[] {
  const out: Opponent[] = [];
  let i: int = 0;
  while (i < src.length) {
    const entry: Opponent = src[i];
    const copy: Opponent = new Opponent();
    copy.carId = entry.carId;
    copy.aiSkill = entry.aiSkill;
    copy.startDelayMs = entry.startDelayMs;
    copy.powerPercent = entry.powerPercent;
    out.push(copy);
    i = i + 1;
  }
  return out;
}

export function validateOpponents(roster: { [key: string]: unknown }[] | nil, allowEmpty: boolean): GameplayResult {
  if (roster == null) {
    return fail("invalid_opponent", "opponent roster must be an array");
  }
  const count: int = roster.length;
  if (!allowEmpty && count == 0) {
    return fail("invalid_opponent", "opponent roster must contain 1 to 15 entries");
  }
  if (count > 15) {
    return fail("invalid_opponent", "opponent roster exceeds 15 entries");
  }
  const parsed: Opponent[] = [];
  let i: int = 0;
  while (i < count) {
    const raw: { [key: string]: unknown } | nil = roster[i];
    if (raw == null) {
      return fail("invalid_opponent", "opponent entry must be an object");
    }
    const carId: string = raw["carId"] as string;
    const aiSkill: int = raw["aiSkill"] as int;
    const startDelayMs: int = raw["startDelayMs"] as int;
    const powerPercent: int = raw["powerPercent"] as int;
    if (carId == null || carId == "") {
      return fail("invalid_opponent", "invalid opponent carId");
    }
    if (aiSkill < 0 || aiSkill > 100) {
      return fail("invalid_opponent", "opponent aiSkill out of range");
    }
    if (startDelayMs < 0 || startDelayMs > 180000) {
      return fail("invalid_opponent", "opponent startDelayMs out of range");
    }
    if (powerPercent < 50 || powerPercent > 150) {
      return fail("invalid_opponent", "opponent powerPercent out of range");
    }
    const opp: Opponent = new Opponent();
    opp.carId = carId;
    opp.aiSkill = aiSkill;
    opp.startDelayMs = startDelayMs;
    opp.powerPercent = powerPercent;
    parsed.push(opp);
    i = i + 1;
  }
  return ok(parsed);
}

export function commitOpponents(list: Opponent[]): GameplayResult {
  activeOpponents = cloneOpponentList(list);
  return ok(null);
}

export function opponents(): GameplayResult {
  return ok(cloneOpponentList(activeOpponents));
}

export function clearOpponents(): GameplayResult {
  activeOpponents = [];
  return ok(null);
}

export function validateLaunch(spec: { [key: string]: unknown } | nil): GameplayResult {
  if (currentPhase == "countdown") {
    return fail("race_in_progress", "race launch already in countdown");
  }
  if (spec == null) {
    return fail("invalid_course", "race launch spec must be an object");
  }
  const courseId: string = spec["courseId"] as string;
  if (courseId == null || courseId == "") {
    return fail("invalid_course", "invalid courseId");
  }
  const laps: int = spec["laps"] as int;
  if (laps < 1 || laps > 99) {
    return fail("invalid_laps", "lap limit must be 1..99");
  }
  const limit: int = spec["timeLimitSeconds"] as int;
  if (limit < 0 || limit > 3600) {
    return fail("invalid_time_limit", "time limit must be 0..3600");
  }
  const diff: string = spec["aiDifficulty"] as string;
  if (diff != "easy" && diff != "normal" && diff != "hard") {
    return fail("invalid_difficulty", "invalid AI difficulty");
  }
  const startType: string = spec["startType"] as string;
  if (startType != "standing" && startType != "rolling" && startType != "staggered") {
    return fail("invalid_start_type", "invalid startType");
  }
  const playerDelay: int = spec["playerStartDelayMs"] as int;
  if (playerDelay < 0 || playerDelay > 180000) {
    return fail("invalid_start_type", "playerStartDelayMs out of range");
  }
  const oppRes: GameplayResult = validateOpponents(spec["opponents"] as { [key: string]: unknown }[], true);
  if (!oppRes.ok) {
    return oppRes;
  }
  const launch: RaceLaunch = new RaceLaunch();
  launch.courseId = courseId;
  launch.reverse = spec["reverse"] == true;
  launch.laps = laps;
  launch.timeLimitSeconds = limit;
  launch.aiDifficulty = diff;
  launch.startType = startType;
  launch.playerStartDelayMs = playerDelay;
  const rawAssists: { [key: string]: unknown } | nil = spec["assists"] as { [key: string]: unknown } | nil;
  const parsedAssists: AssistSettings = new AssistSettings();
  if (rawAssists != null) {
    parsedAssists.abs = rawAssists["abs"] != false;
    parsedAssists.tcs = rawAssists["tcs"] != false;
    parsedAssists.asm = rawAssists["asm"] == true;
    parsedAssists.steeringAssist = rawAssists["steeringAssist"] == true;
  }
  launch.assists = parsedAssists;
  launch.opponents = oppRes.value as Opponent[];
  return ok(launch);
}

export function commitLaunch(launch: RaceLaunch): GameplayResult {
  lapLimit = launch.laps;
  timeLimitSeconds = launch.timeLimitSeconds;
  aiDifficulty = launch.aiDifficulty;
  assistAbs = launch.assists.abs;
  assistTcs = launch.assists.tcs;
  assistAsm = launch.assists.asm;
  assistSteering = launch.assists.steeringAssist;
  if (launch.opponents.length > 0) {
    activeOpponents = cloneOpponentList(launch.opponents);
  }
  currentPhase = "countdown";
  recentLaunch = launch;
  return ok(null);
}

export function lastLaunch(): GameplayResult {
  if (recentLaunch == null) {
    return ok(null);
  }
  const src: RaceLaunch = recentLaunch;
  const copy: RaceLaunch = new RaceLaunch();
  copy.courseId = src.courseId;
  copy.reverse = src.reverse;
  copy.laps = src.laps;
  copy.timeLimitSeconds = src.timeLimitSeconds;
  copy.aiDifficulty = src.aiDifficulty;
  copy.startType = src.startType;
  copy.playerStartDelayMs = src.playerStartDelayMs;
  const a: AssistSettings = new AssistSettings();
  a.abs = src.assists.abs;
  a.tcs = src.assists.tcs;
  a.asm = src.assists.asm;
  a.steeringAssist = src.assists.steeringAssist;
  copy.assists = a;
  copy.opponents = cloneOpponentList(src.opponents);
  return ok(copy);
}
