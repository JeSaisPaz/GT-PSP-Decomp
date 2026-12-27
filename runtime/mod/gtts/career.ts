// gtts:career inside the game's script VM (built with `--module gtts:career`): the player's credits, calendar, diary,
// medals and records, read from and written to the game's own status. Championships are in championship.ts.

type Any = any;

// The game's time for "none yet".
const NO_TIME: int = 0x481907ff;
// The rows of the game's challenges, and its ranks on a course.
const LETTERS: Any = "ABCDEFGHIJKLMNOPQ";
const RANKS: Any = "SABCD";

function fail(code: string, words: string): Any {
  return __var("gtts:events::failure")(code, words);
}

function good(value: Any): Any {
  return __var("gtts:events::success")(value);
}

function isInt(value: Any): boolean {
  return value != null && (value.isInstanceOf(__var("System::Int")) || value.isInstanceOf(__var("System::Long")));
}

// The player's profile, nil until his save, or a new career without one, stands (gtts:events careerStands).
export function profile(): Any {
  if (!__var("gtts:events::careerStands")()) {
    return null;
  }
  const status: Any = __var("main::GlobalStatus::checkout")();
  if (status == null) {
    return null;
  }
  return status.user_profile;
}

// The most credits the game knows: a prize above it is cut there.
export function limit(): Any {
  return __var("main::GlobalStatus::checkout")().config.cash_limit;
}

// The library is about to change the career: the save on the disk is copied once, and the game saves at the next main menu.
export function changing(): void {
  __var("gtts:events::host")("career.backup", [] as Any);
  __var("main::GlobalStatus::game_context").need_save = true;
}

// The game counts money in 64 bits. A mod gets a whole number like any other, which host functions take.
export function credits(): Any {
  const player: Any = profile();
  if (player == null) {
    return __var("gtts:events::unavailable")();
  }
  return good(player.cash.toInt());
}

// Sets the balance; what a mod gave is not prize money of the race that is on.
export function balance(player: Any, cash: Any): void {
  changing();
  __var("gtts:events::paid")(cash - player.cash);
  player.cash = cash;
  shown(player);
}

// The main menu writes the balance and the day over itself only as it opens.
function shown(player: Any): void {
  const page: Any = __var("gtts:tiles::root");
  if (page != null) {
    page["Header"]["Cash"]["TextFace"].text = __var("main::pdiext::MMisc::GetMoneyString")(player.cash);
    page["Header"]["Date"]["TextFace"].text =
      __var("gtts:tiles::context").translate(page, "Arcade", "GAME_DAY").build(player.calendar.getGameDay() + 1);
  }
}

export function addCredits(delta: Any): Any {
  const player: Any = profile();
  if (player == null) {
    return __var("gtts:events::unavailable")();
  }
  // Anything else would be stored as the balance: a text turns it into a text.
  if (!isInt(delta)) {
    return fail("invalid_credits", "addCredits takes a whole number");
  }
  let cash: Any = player.cash + delta;
  if (cash < 0 || cash > 999999999) {
    return fail("invalid_credits", "the balance must stay within 0 to 999999999");
  }
  const most: Any = limit();
  if (cash > most && delta > 0) {
    cash = player.cash > most ? player.cash : most;
  }
  balance(player, cash);
  __var("gtts:ui::trace")("credits add " + delta);
  return good(player.cash.toInt());
}

function setCredits(amount: Any): Any {
  const player: Any = profile();
  if (player == null) {
    return __var("gtts:events::unavailable")();
  }
  if (!isInt(amount) || amount < 0 || amount > limit()) {
    return fail("invalid_credits", "the balance is a whole number from 0 to " + limit());
  }
  balance(player, amount);
  __var("gtts:ui::trace")("credits set " + amount);
  return good(player.cash.toInt());
}

function day(): Any {
  const player: Any = profile();
  if (player == null) {
    return __var("gtts:events::unavailable")();
  }
  return good(player.calendar.getGameDay() + 1);
}

// A page of the menus is open: only their scripts know the texts of the diary.
function onPage(): boolean {
  return __var("main::GameSequence::getCurrentProject")() == "arcade" && !__var("gtts:events::racing")() &&
    __var("gtts:tiles::context") != null && __var("gtts:tiles::context").getCurrentPage() != null;
}

function advanceDay(days: Any): Any {
  const player: Any = profile();
  if (player == null) {
    return __var("gtts:events::unavailable")();
  }
  const count: Any = days == null ? 1 : days;
  if (!isInt(count) || count < 1 || count > 366) {
    return fail("invalid_days", "days is a whole number from 1 to 366");
  }
  if (__var("gtts:events::where")() != 0) {
    return fail("wrong_place", "no day passes on the track");
  }
  changing();
  let i: int = 0;
  const open: boolean = onPage();
  while (i < count) {
    if (open) {
      __var("__projects__::ArcadeProject::incDate")();
    } else {
      // The game's own way out of the race does the rest.
      player.calendar.incDate();
    }
    i = i + 1;
  }
  shown(player);
  __var("gtts:ui::trace")("day advance " + count);
  return day();
}

class Today {
  year: int = 0;
  month: int = 0;
  day: int = 0;
  weekday: int = 0;
}

function today(): Any {
  const player: Any = profile();
  if (player == null) {
    return __var("gtts:events::unavailable")();
  }
  const calendar: Any = player.calendar;
  // The game counts its days as astronomers do (day 0 was a Monday); its own today() answers nothing. The date is
  // Fliegel and Van Flandern's reckoning.
  const day: int = calendar.gameDayToDay(calendar.getGameDay());
  let left: int = day + 68569;
  const centuries: int = left * 4 / 146097;
  left = left - (146097 * centuries + 3) / 4;
  const years: int = 4000 * (left + 1) / 1461001;
  left = left - 1461 * years / 4 + 31;
  const months: int = 80 * left / 2447;
  const t: Today = new Today();
  t.day = left - 2447 * months / 80;
  t.month = months + 2 - 12 * (months / 11);
  t.year = 100 * (centuries - 49) + years + months / 11;
  // 0 is Sunday, as in clock().
  t.weekday = (day + 1) % 7;
  return good(t);
}

// ---- the diary, in the words of the game's own page (LogsRoot)

class Entry {
  day: int = 0;
  kind: string = "race";
  text: string = "";
}

function carName(words: Any, code: Any, colour: Any): Any {
  const name: Any = __var("main::gtengine::MSpecDB::getCarShortName")(code);
  const paint: Any = __var("main::gtengine::MSpecDB::getCarColorName")(code, colour);
  return __var("gtts:std::text_trim")(paint) == "" ? name : words("CAR_NAME_FORMAT").build(name, paint);
}

function garageText(words: Any, event: Any): string {
  const kind: Any = event[2];
  if (kind != "NETWORK_GIVE" && kind != "NETWORK_TAKE") {
    return words(kind) + " " + carName(words, event[3], event[4]);
  }
  const other: string = kind == "NETWORK_GIVE" ? "NETWORK_TAKE" : "NETWORK_GIVE";
  const who: Any = words("WHO_FORMAT").build(event[6]);
  if (event[3] != __var("main::gtengine::MSpecDB::NO_CODE32")) {
    return words(other + "_TRADE") + " " + who + ", " + carName(words, event[3], event[4]);
  }
  return words(other) + " " + who + ", " + words("CAR_COUNT_FORMAT").build(event[5]);
}

function challengeText(words: Any, event: Any): string {
  const place: Any = __var("__projects__::ArcadeProject::LicenseUtil::GetCategoryIdAndCategoryIndex")(
    __var("__projects__::ArcadeProject::LicenseUtil::GetIndexByLicenseId")(event[2]));
  const medal: Any = words("LicenseGT5M", ["THE_GOLD", "THE_SILVER", "THE_BRONZE"][event[3]]);
  return words("RUN_LICENSE") + " " + LETTERS.substr(place[0], 1) + "-" + (place[1] + 1) + ", " +
    (event[5] == "" ? medal : words("LICENSE_FORMAT").build(medal, event[5]));
}

function raceText(words: Any, event: Any): string {
  const mode: Any = event[5];
  let label: Any = __var("main::gtengine::MSpecDB::getCourseLabel")(event[4]);
  let layout: string = "LAYOUT_NORMAL";
  if (label.beginWith("r_")) {
    label = label.substr(2);
    layout = "LAYOUT_REVERSE";
  }
  let text: string = words("RUN_COURSE_" + mode) + " " + words("CourseName", label) + " / " + words("TrialSetting", layout);
  if (mode == "SINGLE_RACE") {
    return text + ", " + words("LEVEL_FORMAT").build(RANKS.substr(event[6], 1));
  }
  if (mode == "DRIFT_TRIAL") {
    text = text + " / " + words("TrialSetting", event[7] == 0 ? "SECTION" : "FULL_LAP");
  }
  return text + ", " + carName(words, event[2], event[3]) + ", " + words("RESULT_FORMAT").build(event[6] + 1, event[8]);
}

function history(count: Any): Any {
  const player: Any = profile();
  if (player == null) {
    return __var("gtts:events::unavailable")();
  }
  if (count != null && (!isInt(count) || count < 1 || count > 100)) {
    return fail("invalid_count", "count is a whole number from 1 to 100");
  }
  if (!onPage()) {
    return fail("wrong_place", "the diary can be read in the menus only");
  }
  const page: Any = __var("__projects__::ArcadeProject::LogsRoot");
  const context: Any = __var("gtts:tiles::context");
  const words: Any = (key: Any, more: Any): Any => {
    return more == null ? context.translate(page, key) : context.translate(page, key, more);
  };
  const calendar: Any = player.calendar;
  const out: Entry[] = [];
  let i: int = calendar.getEventSize() - 1;
  while (i >= 0 && (count == null || out.length < count)) {
    const event: Any = calendar.getEvent(i);
    const kind: Any = event[0];
    if (kind != "NO_EVENT") {
      const e: Entry = new Entry();
      e.day = calendar.dayToGameDay(event[1]) + 1;
      if (kind == "GARAGE") {
        e.kind = "garage";
        e.text = garageText(words, event);
      } else if (kind == "RUN_LICENSE") {
        e.kind = "challenge";
        e.text = challengeText(words, event);
      } else {
        e.text = raceText(words, event);
      }
      e.text = __var("gtts:std::text_trim")(e.text);
      out.push(e);
    }
    i = i - 1;
  }
  return good(out);
}

// ---- numbers of the career

class Statistics {
  kilometres: float = 0.0;
  earned: int = 0;
  wins: int = 0;
  cars: int = 0;
}

function statistics(): Any {
  const player: Any = profile();
  if (player == null) {
    return __var("gtts:events::unavailable")();
  }
  const s: Statistics = new Statistics();
  s.kilometres = player.total_running_km;
  s.earned = player.total_cash > 2147483647 ? 2147483647 : player.total_cash.toInt();
  s.wins = player.singlerace_count_of_1st;
  s.cars = player.garage.getMyAllCarCount();
  return good(s);
}

function playerName(): Any {
  const name: Any = __var("main::pdiext::MSystemUtility::getNickname")();
  // The PC has no nickname to give; the game itself then calls the player that.
  return good(name == null || name == "" ? "Player" : name);
}

class ChallengeResult {
  medal: string = "none";
  bestTimeMs: int = 0;
}

// A time or score of the records; 0 for none.
function known(value: Any): int {
  return value == null || value < 0 || value >= NO_TIME ? 0 : value.toInt();
}

// The best entry of a board of records, nil while it has none.
function best(board: Any): Any {
  const first: Any = board == null ? null : board[0];
  return first == null || first.car == __var("main::gtengine::MSpecDB::NO_CODE64") ? null : first;
}

function challenge(id: Any): Any {
  if (id == null || !id.isInstanceOf(__var("System::String")) || id.size != 3 || id.substr(1, 1) != "-") {
    return fail("invalid_challenge", "a challenge is named like A-1");
  }
  // The game's rfind searches from the front.
  const row: int = LETTERS.rfind(id.substr(0, 1));
  const digits: Any = "123456";
  const column: int = digits.rfind(id.substr(2, 1));
  if (row < 0 || column < 0) {
    return fail("invalid_challenge", "the challenges are A-1 to Q-6");
  }
  const player: Any = profile();
  if (player == null) {
    return __var("gtts:events::unavailable")();
  }
  const kept: Any = player.record.licenses[row * 6 + column];
  const r: ChallengeResult = new ChallengeResult();
  const medal: Any = kept.result;
  if (medal >= 0 && medal <= 2) {
    r.medal = ["gold", "silver", "bronze"][medal];
    r.bestTimeMs = known(kept.best_time);
  }
  return good(r);
}

class CourseRecord {
  rank: string = "D";
  bestTimeMs: int = 0;
  driftPoints: int = 0;
  driftLapPoints: int = 0;
}

function record(courseId: Any): Any {
  const code: Any = __var("gtts:launch::courseCode")(courseId);
  if (code == null) {
    return fail("invalid_course", "courseId is not a course of the game");
  }
  const player: Any = profile();
  if (player == null) {
    return __var("gtts:events::unavailable")();
  }
  const kept: Any = player.record;
  const r: CourseRecord = new CourseRecord();
  const level: Any = kept.getBoardSR(code);
  if (level != null && level.rank >= 0 && level.rank <= 4) {
    r.rank = RANKS.substr(level.rank, 1);
  }
  const times: Any = kept.getBoardTA(code);
  if (times != null) {
    const lap: Any = best(times.table);
    r.bestTimeMs = lap == null ? 0 : known(lap.time);
  }
  const drifts: Any = kept.getBoardDA(code);
  if (drifts != null) {
    const sections: Any = best(drifts.table);
    r.driftPoints = sections == null ? 0 : sections.point.toInt();
    const full: Any = best(drifts.table_endless);
    r.driftLapPoints = full == null ? 0 : full.point.toInt();
  }
  return good(r);
}

// Puts the car with spec database label `label` in the garage, in its first colour.
export function addCar(label: Any): Any {
  const player: Any = profile();
  if (player == null) {
    return __var("gtts:events::unavailable")();
  }
  const found: Any = __var("gtts:cars::find")(label);
  if (!found.ok) {
    return found;
  }
  changing();
  player.garage.addCar(found.value, 0);
  __var("gtts:ui::trace")("car add " + label);
  return good(0);
}

// ---- championships

function defineChampionship(spec: Any): Any {
  return __var("gtts:championship::define")(spec);
}

function openChampionship(id: Any): Any {
  return __var("gtts:championship::open")(id);
}

function standing(id: Any): Any {
  return __var("gtts:championship::standing")(id);
}

function resetChampionship(id: Any): Any {
  return __var("gtts:championship::reset")(id);
}
