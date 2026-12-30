// The championships of gtts:career (built with `--module gtts:championship`): rounds that are races of launch.ts, a
// table, a fee and prizes, and the page that shows them.
//
// What a championship is stands in the mod; how far the player got is a record beside the career ("cup.load",
// "cup.store" of host_save.cpp), which after a start is always the one of the career that was loaded. Money, cars and
// that record change together in one call, so whenever the game stops, both are before the step or both are after it.
type Any = any;

const DRIVERS: int = 4;  // the player is 0, 1 to 3 are the others as the rounds list them
const MOST_CUPS: int = 16;
const MOST_ROUNDS: int = 30;
const MOST_OWED: int = 16;

class Cup {
  mod: int = -1;
  id: string = "";
  name: string = "";
  rounds: Any = null;
  courses: Any = null;
  points: Any = null;
  fee: int = 0;
  cars: Any = null;
  power: int = 0;
  prizes: Any = null;
  once: boolean = true;
  drivers: Any = null;
  others: int = 0;
  // Whether some round is driven in the player's own car.
  own: boolean = false;
  onRound: Any = null;
  onEnd: Any = null;
  page: string = "";
}

class Row {
  name: string = "";
  points: int = 0;
  player: boolean = false;
}

class Standing {
  id: string = "";
  round: int = 0;
  rounds: int = 0;
  table: Row[] = [];
  finished: boolean = false;
}

let cups: Cup[] = [];
let listening: boolean = false;
// The championship whose page opens when the player is back from the race.
let waiting: Any = null;

function host(name: string, args: Any): Any {
  return __var("gtts:events::host")(name, args);
}

function fail(code: string, words: string): Any {
  return __var("gtts:events::failure")(code, words);
}

function good(value: Any): Any {
  return __var("gtts:events::success")(value);
}

function isMap(value: Any): Any {
  return __var("gtts:events::isMap")(value);
}

function isList(value: Any): boolean {
  return value != null && value.isInstanceOf(__var("System::Array"));
}

// A text of 1 to `most` bytes.
function isShort(value: Any, most: int): boolean {
  return __var("gtts:events::isText")(value) && value.size > 0 && value.size <= most;
}

function whole(value: Any, low: int, high: int): Any {
  return __var("gtts:launch::amount")(value, low, high);
}

function money(amount: Any): string {
  return "Cr. " + __var("main::pdiext::MMisc::GetMoneyString")(amount);
}

// ---- words

function word(en: string, fr: string, es: string): string {
  const language: string = __var("gtts:pages::language")();
  return language == "fr" ? fr : language == "es" ? es : en;
}

function place(n: int): string {
  if (n < 1 || n > DRIVERS) {
    return "-";
  }
  const language: string = __var("gtts:pages::language")();
  if (language == "fr") {
    return n == 1 ? "1er" : n + "e";
  }
  if (language == "es") {
    return n + ".\u00ba";
  }
  const names: string[] = ["1st", "2nd", "3rd", "4th"];
  return names[n - 1];
}

function courseName(courseId: Any): string {
  // A mod's track has a label of ours; one that is not there is shown by its name.
  const wanted: Any = __var("gtts:events::host")("courses.label", [courseId] as Any);
  const label: Any = wanted == "" ? courseId : wanted;
  const back: boolean = label.beginWith("r_");
  const data: Any = __var("main::pdiapp::XmlUtil::loadCourseMap")("/textdata/gt5m/courselist.xml", "CourseData", "course", "code");
  const entry: Any = data.map[__var("main::gtengine::MSpecDB::getCourseCode")(back ? label.substr(2) : label)];
  const name: string = entry == null ? label : __var("gtts:race_state::menuName")(entry);
  return back ? name + " (R)" : name;
}

function shortName(carId: Any): string {
  return __var("main::gtengine::MSpecDB::getCarShortName")(__var("main::gtengine::MSpecDB::getCarCode")(carId));
}

// ---- what the player did in it

class Kept {
  // Entered and not at its end.
  on: boolean = false;
  done: int = 0;
  // For each driver: points, firsts, seconds, thirds, fourths, place in the last round (5 for none).
  rows: Any = null;
  over: boolean = false;
  place: int = 0;
  // The prize cars the garage had no room for.
  owed: Any = null;
}

function fresh(): Kept {
  const k: Kept = new Kept();
  k.owed = [] as Any;
  k.rows = [[0, 0, 0, 0, 0, 5], [0, 0, 0, 0, 0, 5], [0, 0, 0, 0, 0, 5], [0, 0, 0, 0, 0, 5]];
  return k;
}

function load(cup: Cup): Kept {
  const k: Kept = fresh();
  const kept: Any = host("cup.load", [cup.mod, cup.id]);
  if (kept != null) {
    k.on = kept["on"];
    k.done = kept["done"];
    k.rows = kept["rows"];
    k.over = kept["over"];
    k.place = kept["place"];
    k.owed = kept["owed"];
  }
  return k;
}

function store(cup: Cup, k: Kept): boolean {
  const kept: Any = { on: k.on, done: k.done, rows: k.rows, over: k.over, place: k.place, owed: k.owed };
  return host("cup.store", [cup.mod, cup.id, kept]);
}

// Whether driver `a` stands before `b`: more points, then more wins, seconds and so on, then the last round.
function ahead(rows: Any, a: int, b: int): boolean {
  let i: int = 0;
  while (i < 5) {
    if (rows[a][i] != rows[b][i]) {
      return rows[a][i] > rows[b][i];
    }
    i = i + 1;
  }
  return rows[a][5] != rows[b][5] ? rows[a][5] < rows[b][5] : a < b;
}

// The drivers in the order of the table; those who never take part are left out.
function order(cup: Cup, k: Kept): int[] {
  const out: int[] = [];
  let i: int = 0;
  while (i < DRIVERS) {
    if (i <= cup.others || k.rows[i][5] < 5 || k.rows[i][0] > 0) {
      let at: int = out.length;
      out.push(i);
      while (at > 0 && ahead(k.rows, i, out[at - 1])) {
        out[at] = out[at - 1];
        at = at - 1;
      }
      out[at] = i;
    }
    i = i + 1;
  }
  return out;
}

// The car a driver has in the round that comes, or had in the last one that he drove; "" for none.
function carOf(cup: Cup, driver: int, round: int): string {
  let i: int = round < cup.rounds.size ? round : cup.rounds.size - 1;
  while (i >= 0) {
    const spec: Any = cup.rounds[i];
    if (driver == 0) {
      return spec["playerCarId"] == null ? "" : spec["playerCarId"];
    }
    if (isList(spec["opponents"]) && spec["opponents"].size >= driver) {
      const id: Any = spec["opponents"][driver - 1]["carId"];
      return id == null ? "" : id;
    }
    i = i - 1;
  }
  return "";
}

function driverName(cup: Cup, driver: int): string {
  if (driver == 0) {
    return word("You", "Vous", "T\u00fa");
  }
  if (cup.drivers != null && cup.drivers.size >= driver) {
    return cup.drivers[driver - 1];
  }
  return word("Driver ", "Pilote ", "Piloto ") + (driver + 1);
}

function view(cup: Cup, k: Kept): Standing {
  const s: Standing = new Standing();
  s.id = cup.id;
  s.round = k.done;
  s.rounds = cup.rounds.size;
  s.finished = k.over;
  const drivers: int[] = order(cup, k);
  let i: int = 0;
  while (i < drivers.length) {
    const r: Row = new Row();
    r.name = driverName(cup, drivers[i]);
    r.points = k.rows[drivers[i]][0];
    r.player = drivers[i] == 0;
    s.table.push(r);
    i = i + 1;
  }
  return s;
}

function trace(cup: Cup, words: string): void {
  __var("gtts:ui::trace")("championship " + cup.id + " " + words);
}

// ---- money and cars

// Credits won: never above what the game knows, and counted with the prizes of the career.
function earn(amount: int): void {
  const player: Any = __var("gtts:career::profile")();
  const most: Any = __var("gtts:career::limit")();
  let cash: Any = player.cash + amount;
  if (cash > most) {
    cash = player.cash > most ? player.cash : most;
  }
  __var("gtts:career::balance")(player, cash);
  player.total_cash = player.total_cash + amount;
}

// The prize car, as the game gives its presents; false when the garage has no room for it.
function handOver(cup: Cup, carId: string): boolean {
  const player: Any = __var("gtts:career::profile")();
  const code: Any = __var("main::gtengine::MSpecDB::getCarCode")(carId);
  // A car of a mod that is no longer there waits for it, too.
  if (code == __var("main::gtengine::MSpecDB::NO_CODE64") || __var("gtts:cars::park")(player, code, 0, carId) != null) {
    return false;
  }
  player.calendar.putGarageEvent("GET_PRESENT", code, 0);
  trace(cup, "car " + carId);
  return true;
}

// The last round is driven: the place. A prize car waits in the record until it is handed over.
function end(cup: Cup, k: Kept): void {
  const drivers: int[] = order(cup, k);
  let i: int = 0;
  while (drivers[i] != 0) {
    i = i + 1;
  }
  k.on = false;
  k.over = true;
  k.place = i + 1;
  if (i < cup.prizes.size && cup.prizes[i]["carId"] != null && k.owed.size < MOST_OWED) {
    k.owed.push(cup.prizes[i]["carId"]);
  }
}

// Hands over the cars that wait, as far as the garage has room.
function deliver(cup: Cup, k: Kept): void {
  const left: Any = [] as Any;
  let i: int = 0;
  while (i < k.owed.size) {
    if (!handOver(cup, k.owed[i])) {
      left.push(k.owed[i]);
    }
    i = i + 1;
  }
  if (left.size < k.owed.size) {
    k.owed = left;
    store(cup, k);
  }
}

// Writes down what was driven, then pays: a record that cannot be kept brings nothing. False then.
function keep(cup: Cup, k: Kept): boolean {
  if (!store(cup, k)) {
    trace(cup, "not kept: the mods' data is full or cannot be used");
    return false;
  }
  if (k.over) {
    const credits: Any = k.place <= cup.prizes.size ? cup.prizes[k.place - 1]["credits"] : null;
    if (credits != null && credits > 0) {
      earn(credits);
    }
    trace(cup, "finished place=" + k.place + " prize=" + (credits == null ? 0 : credits));
    deliver(cup, k);
  }
  return true;
}

// The mod was changed and has no more rounds than were driven, or a prize car waits: both are settled where the
// career is open.
function settle(cup: Cup): Kept {
  const k: Kept = load(cup);
  if (k.on && k.done >= cup.rounds.size) {
    __var("gtts:career::changing")();
    end(cup, k);
    if (!keep(cup, k)) {
      return load(cup);
    }
    if (cup.onEnd != null) {
      __var("gtts:events::call")(cup.mod, cup.onEnd, view(cup, k));
    }
  } else if (k.owed.size > 0) {
    __var("gtts:career::changing")();
    deliver(cup, k);
  }
  return k;
}

// A race of `cup` was driven to its end (launch.ts). It counts once: the race forgets its championship first.
export function raced(cup: Cup, result: Any): void {
  const k: Kept = load(cup);
  if (!k.on) {
    return;
  }
  __var("gtts:career::changing")();
  let i: int = 0;
  while (i < DRIVERS) {
    k.rows[i][5] = 5;
    i = i + 1;
  }
  i = 0;
  while (i < result.order.size && i < DRIVERS) {
    const row: Any = k.rows[result.order[i]];
    row[0] = row[0] + (i < cup.points.size ? cup.points[i] : 0);
    row[i + 1] = row[i + 1] + 1;
    row[5] = i + 1;
    i = i + 1;
  }
  k.done = k.done + 1;
  trace(cup, "round " + k.done + "/" + cup.rounds.size + " place=" + result.position + " points=" + k.rows[0][0]);
  if (k.done >= cup.rounds.size) {
    end(cup, k);
  }
  if (!keep(cup, k)) {
    return;
  }
  if (cup.onRound != null) {
    __var("gtts:events::call")(cup.mod, cup.onRound, view(cup, k));
  }
  if (k.over && cup.onEnd != null) {
    __var("gtts:events::call")(cup.mod, cup.onEnd, view(cup, k));
  }
}

// ---- which cars may take part

function byPower(cup: Cup): Any {
  const filter: Any = {};
  if (cup.power > 0) {
    filter["maxPowerPs"] = cup.power;
  }
  return __var("gtts:cars::cars")(filter).value;
}

// Whether the car is in the garage, on the list and fit for the course; its power is not looked at.
function may(cup: Cup, course: Any, label: string): boolean {
  const code: Any = __var("main::gtengine::MSpecDB::getCarCode")(label);
  // A round on a track that is not installed: no car drives it.
  return course != null && __var("gtts:career::profile")().garage.hasCar(code) &&
    (cup.cars == null || __var("gtts:std::list_includes")(cup.cars, label)) &&
    __var("main::gtengine::MSpecDB::canRun")(code, course);
}

// The cars of the garage that may drive the round `round`.
function able(cup: Cup, round: int): Any {
  const course: Any = __var("gtts:launch::courseCode")(cup.rounds[round]["courseId"]);
  const all: Any = cup.cars == null || cup.power > 0 ? byPower(cup) : cup.cars;
  const out: Any = [] as Any;
  let i: int = 0;
  while (i < all.size) {
    if (may(cup, course, all[i])) {
      out.push(all[i]);
    }
    i = i + 1;
  }
  return out;
}

// The car the player would drive in; "" when he has none, or it may not take part.
function mine(cup: Cup, round: int): string {
  const car: Any = __var("gtts:launch::owned")();
  if (car == null) {
    return "";
  }
  const label: Any = car.getCarLabel();
  const power: Any = cup.power > 0 ? __var("gtts:cars::carSpec")(label).value.powerPs : 1;
  return power > 0 && (cup.power == 0 || power <= cup.power) &&
    may(cup, __var("gtts:launch::courseCode")(cup.rounds[round]["courseId"]), label) ? label : "";
}

// ---- the page

function tell(cup: Cup, words: string): void {
  __var("gtts:pages::ask")({ title: cup.name, text: words });
}

function closeAll(cup: Cup): void {
  if (cup.page != "") {
    __var("gtts:pages::closePage")(cup.page);
    cup.page = "";
  }
}

function abandon(cup: Cup): void {
  __var("gtts:career::changing")();
  const k: Kept = fresh();
  k.owed = load(cup).owed;
  store(cup, k);
  trace(cup, "given up");
}

// Enters the championship if the player is not in it, and starts its next round.
function drive(cup: Cup): void {
  const before: Kept = load(cup);
  const k: Kept = before.on ? before : fresh();
  const spec: Any = cup.rounds[k.done];
  const player: Any = __var("gtts:career::profile")();
  if (!before.on && player.cash < cup.fee) {
    tell(cup, word("You do not have enough credits.", "Vous n'avez pas assez de cr\u00e9dits.", "No tienes suficientes cr\u00e9ditos."));
    return;
  }
  k.on = true;
  k.owed = before.owed;
  if (!store(cup, k)) {
    tell(cup, word("The championship cannot be saved.", "Le championnat ne peut pas \u00eatre sauvegard\u00e9.", "El campeonato no se puede guardar."));
    return;
  }
  const started: Any = __var("gtts:launch::race")(spec);
  if (!started.ok) {
    store(cup, before);
    trace(cup, "not started: " + started.message);
    tell(cup, started.message);
    return;
  }
  __var("gtts:launch::running")().cup = cup;
  waiting = cup;
  if (!before.on) {
    __var("gtts:career::balance")(player, player.cash - cup.fee);
    trace(cup, "entered fee=" + cup.fee);
  }
}

function start(cup: Cup): void {
  const k: Kept = load(cup);
  const round: int = k.on ? k.done : 0;
  if (cup.rounds[round]["playerCarId"] == null && mine(cup, round) == "") {
    choose(cup, round);
    return;
  }
  if (k.on || cup.fee == 0) {
    drive(cup);
    return;
  }
  const answer: Any = (e: Any): void => {
    if (e["button"] == 0) {
      drive(cup);
    }
  };
  __var("gtts:pages::ask")({
    title: cup.name,
    text: word("The entry fee is ", "Les frais d'inscription sont de ", "La inscripci\u00f3n cuesta ") + money(cup.fee) + ".",
    buttons: [word("Enter", "S'inscrire", "Inscribirse"), word("Cancel", "Annuler", "Cancelar")],
    onAnswer: answer,
  });
}

function choose(cup: Cup, round: int): void {
  const cars: Any = able(cup, round);
  if (cars.size == 0) {
    tell(cup, word("None of your cars may take part.", "Aucune de vos voitures ne peut participer.", "Ninguno de tus coches puede participar."));
    return;
  }
  let page: Any = null;
  const pick: Any = (e: Any): void => {
    __var("gtts:cars::selectCar")(e["carId"]);
    __var("gtts:pages::closePage")(page);
    show(cup);
  };
  // A block of a page holds 500 cars; a full garage has more.
  const items: Any = [] as Any;
  let i: int = 0;
  while (i < cars.size) {
    if (i % 500 == 0) {
      items.push({ kind: "cars", id: "cars" + i, cars: [] as Any, onPress: pick });
    }
    items[items.size - 1]["cars"].push(cars[i]);
    i = i + 1;
  }
  page = __var("gtts:pages::openPage")({
    title: word("Choose your car", "Choisissez votre voiture", "Elige tu coche"), subtitle: cup.name, items: items,
  }).value;
}

function giveUp(cup: Cup): void {
  const answer: Any = (e: Any): void => {
    if (e["button"] == 0) {
      abandon(cup);
      show(cup);
    }
  };
  __var("gtts:pages::ask")({
    title: cup.name,
    text: word("Give up the championship? Your points and the entry fee are lost.",
      "Abandonner le championnat ? Vos points et les frais d'inscription sont perdus.",
      "\u00bfAbandonar el campeonato? Perder\u00e1s los puntos y la inscripci\u00f3n."),
    buttons: [word("Give up", "Abandonner", "Abandonar"), word("Go on", "Continuer", "Seguir")],
    onAnswer: answer,
  });
}

function prizeText(prize: Any): string {
  let words: string = "";
  if (prize["credits"] != null && prize["credits"] > 0) {
    words = money(prize["credits"]);
  }
  if (prize["carId"] != null) {
    words = words + (words == "" ? "" : " + ") + shortName(prize["carId"]);
  }
  return words == "" ? "-" : words;
}

function rulesText(cup: Cup): string {
  let words: string = "";
  if (cup.power > 0) {
    words = word("Cars up to ", "Voitures jusqu'\u00e0 ", "Coches de hasta ") + cup.power + word(" PS", " ch", " CV");
  }
  if (cup.cars != null) {
    let names: string = "";
    let i: int = 0;
    while (i < cup.cars.size && i < 6) {
      names = names + (i == 0 ? "" : ", ") + shortName(cup.cars[i]);
      i = i + 1;
    }
    words = words + (words == "" ? "" : ". ") + word("Allowed: ", "Autoris\u00e9es : ", "Permitidos: ") + names + (cup.cars.size > 6 ? "..." : "");
  }
  return words;
}

function show(cup: Cup): Any {
  const k: Kept = settle(cup);
  const rounds: int = cup.rounds.size;
  const drivers: int[] = order(cup, k);
  const items: Any = [] as Any;
  if (k.over) {
    let words: string = word("You finished ", "Vous terminez ", "Has quedado ") + place(k.place) + ".";
    if (k.place <= cup.prizes.size && prizeText(cup.prizes[k.place - 1]) != "-") {
      words = words + word(" Prize: ", " Prix : ", " Premio: ") + prizeText(cup.prizes[k.place - 1]) + ".";
    }
    if (k.owed.size > 0) {
      words = words + word(" Your garage is full: the car waits here.", " Votre garage est plein : la voiture attend ici.",
        " Tu garaje est\u00e1 lleno: el coche espera aqu\u00ed.");
    }
    items.push({ kind: "label", id: "result", text: words });
  } else {
    items.push({ kind: "progress", id: "done", text: word("Races", "Courses", "Carreras"), value: k.done, max: rounds });
  }
  const table: Any = [] as Any;
  let at: int = 0;
  let i: int = 0;
  while (i < drivers.length) {
    const d: int = drivers[i];
    if (d == 0) {
      at = i;
    }
    let car: string = carOf(cup, d, k.done);
    if (car == "" && d == 0) {
      car = mine(cup, k.done < rounds ? k.done : rounds - 1);
    }
    table.push(["" + (i + 1), driverName(cup, d), car == "" ? "-" : shortName(car), "" + k.rows[d][1], "" + k.rows[d][0]]);
    i = i + 1;
  }
  items.push({ kind: "table", id: "table", rows: table, marked: at, head: [word("Pos.", "Pos.", "Pos."),
    word("Driver", "Pilote", "Piloto"), word("Car", "Voiture", "Coche"), word("Wins", "Victoires", "Victorias"), word("Points", "Points", "Puntos")] });
  const next: int = k.on ? k.done : 0;
  const open: boolean = !k.over || !cup.once;
  if (open) {
    const go: Any = (e: Any): void => {
      start(cup);
    };
    items.push({ kind: "button", id: "next", value: cup.courses[next], onPress: go,
      text: k.over ? word("Drive it again", "Recommencer", "Volver a correr") : k.on || cup.fee == 0
        ? word("Next race", "Prochaine course", "Pr\u00f3xima carrera")
        : word("Enter: ", "Inscription : ", "Inscripci\u00f3n: ") + money(cup.fee) });
    if (cup.rounds[next]["playerCarId"] == null) {
      const car: string = mine(cup, next);
      const pick: Any = (e: Any): void => {
        choose(cup, next);
      };
      items.push({ kind: "button", id: "car", text: word("Your car", "Votre voiture", "Tu coche"), onPress: pick,
        value: car == "" ? word("Choose one", "\u00c0 choisir", "Elige uno") : shortName(car) });
    }
  }
  items.push({ kind: "heading", text: word("Rounds", "Manches", "Carreras") });
  const list: Any = [] as Any;
  i = 0;
  while (i < rounds) {
    list.push(["" + (i + 1), cup.courses[i], "" + cup.rounds[i]["laps"], i < k.done && (k.on || k.over) ? "\u25cb" : ""]);
    i = i + 1;
  }
  items.push({ kind: "table", id: "rounds", rows: list, marked: k.on ? k.done : -1,
    head: ["", word("Course", "Circuit", "Circuito"), word("Laps", "Tours", "Vueltas"), ""] });
  if (cup.prizes.size > 0) {
    items.push({ kind: "heading", text: word("Prizes", "Prix", "Premios") });
    const won: Any = [] as Any;
    i = 0;
    while (i < cup.prizes.size) {
      won.push([place(i + 1), prizeText(cup.prizes[i])]);
      i = i + 1;
    }
    items.push({ kind: "table", id: "prizes", rows: won });
  }
  const rules: string = rulesText(cup);
  if (rules != "" && cup.own) {
    items.push({ kind: "label", id: "rules", text: rules });
  }
  if (k.on) {
    const stop: Any = (e: Any): void => {
      giveUp(cup);
    };
    items.push({ kind: "button", id: "stop", text: word("Give up", "Abandonner", "Abandonar"), onPress: stop });
  }
  closeAll(cup);
  const opened: Any = __var("gtts:pages::openPage")({
    title: cup.name, background: "menu", items: items, focus: open ? "next" : "table",
    subtitle: k.over ? word("Finished", "Termin\u00e9", "Terminado")
      : word("Round ", "Manche ", "Carrera ") + (k.done + 1) + word(" of ", " sur ", " de ") + rounds,
  });
  if (opened.ok) {
    cup.page = opened.value;
    return good(null);
  }
  return opened;
}

// The menu `name` has opened (loader.ts): back from a round, its championship's page comes.
export function menu(name: Any): void {
  if (waiting == null || name != "TopRoot") {
    return;
  }
  const cup: Cup = waiting;
  waiting = null;
  if (__var("gtts:events::own")(cup.mod)) {
    show(cup);
  }
  __var("gtts:events::own")(-1);
}

function stopped(mod: int): void {
  const left: Cup[] = [];
  let i: int = 0;
  while (i < cups.length) {
    if (cups[i].mod != mod) {
      left.push(cups[i]);
    }
    i = i + 1;
  }
  cups = left;
  if (waiting != null && waiting.mod == mod) {
    waiting = null;
  }
}

// ---- what mods call

function bad(words: string): Any {
  return fail("invalid_championship", words);
}

function takePrizes(cup: Cup, list: Any): string {
  cup.prizes = [] as Any;
  if (!isList(list) || list.size > DRIVERS) {
    return "prizes must be a list of at most 4";
  }
  let i: int = 0;
  while (i < list.size) {
    const p: Any = list[i];
    if (!isMap(p) || (p["credits"] != null && whole(p["credits"], 0, 99000000) == null)) {
      return "a prize has credits, 0 to 99000000, or a carId, or both";
    }
    if (p["carId"] != null && !__var("gtts:cars::find")(p["carId"]).ok) {
      return "a prize's carId is not a car of the game";
    }
    cup.prizes.push({ credits: p["credits"], carId: p["carId"] });
    i = i + 1;
  }
  return "";
}

function takeAllowed(cup: Cup, given: Any): string {
  if (given == null) {
    return "";
  }
  if (!isMap(given)) {
    return "allowed must be an object";
  }
  if (given["maxPowerPs"] != null) {
    const power: Any = whole(given["maxPowerPs"], 1, 9999);
    if (power == null) {
      return "maxPowerPs must be a whole number from 1 to 9999";
    }
    cup.power = power;
  }
  const list: Any = given["cars"];
  if (list == null) {
    return "";
  }
  if (!isList(list) || list.size == 0 || list.size > 500) {
    return "allowed.cars must be a list of 1 to 500 cars";
  }
  cup.cars = [] as Any;
  let i: int = 0;
  while (i < list.size) {
    if (!__var("gtts:cars::find")(list[i]).ok) {
      return "allowed.cars has something that is not a car of the game";
    }
    cup.cars.push(list[i]);
    i = i + 1;
  }
  return "";
}

// The mod keeps no hand on what was checked: maps and lists are copied, as deep as a race goes.
function copy(value: Any, depth: int): Any {
  if (depth == 0 || (!isMap(value) && !isList(value))) {
    return value;
  }
  let i: int = 0;
  if (isList(value)) {
    const list: Any = [] as Any;
    while (i < value.size) {
      list.push(copy(value[i], depth - 1));
      i = i + 1;
    }
    return list;
  }
  const map: Any = {};
  const keys: Any = __var("gtts:std::map_keys")(value);
  while (i < keys.size) {
    map[keys[i]] = copy(value[keys[i]], depth - 1);
    i = i + 1;
  }
  return map;
}

function takeRounds(cup: Cup, list: Any): string {
  if (!isList(list) || list.size == 0 || list.size > MOST_ROUNDS) {
    return "rounds must be a list of 1 to 30 races";
  }
  cup.rounds = [] as Any;
  cup.courses = [] as Any;
  let i: int = 0;
  while (i < list.size) {
    const spec: Any = copy(list[i], 5);
    const made: Any = __var("gtts:launch::plan_of")(spec, true);
    if (!made.ok) {
      return "round " + (i + 1) + ": " + made.message;
    }
    const others: int = made.value.opponents.size;
    cup.others = others > cup.others ? others : cup.others;
    cup.own = cup.own || spec["playerCarId"] == null ? true : false;
    cup.rounds.push(spec);
    cup.courses.push(courseName(spec["courseId"]));
    i = i + 1;
  }
  return "";
}

function takePoints(cup: Cup, list: Any): string {
  if (!isList(list) || list.size == 0 || list.size > DRIVERS) {
    return "points must be a list of 1 to 4";
  }
  cup.points = [] as Any;
  let i: int = 0;
  while (i < list.size) {
    const points: Any = whole(list[i], 0, 100000);
    if (points == null) {
      return "points are whole numbers from 0 to 100000";
    }
    cup.points.push(points);
    i = i + 1;
  }
  return "";
}

function takeDrivers(cup: Cup, list: Any): string {
  if (list == null) {
    return "";
  }
  if (!isList(list) || list.size > DRIVERS - 1) {
    return "drivers must be a list of at most 3 names";
  }
  cup.drivers = [] as Any;
  let i: int = 0;
  while (i < list.size) {
    if (!isShort(list[i], 31)) {
      return "a driver's name must be a text of 1 to 31 bytes";
    }
    cup.drivers.push(list[i]);
    i = i + 1;
  }
  return "";
}

// The place in `cups` of the running mod's championship `id`, -1 when it has none.
function indexOf(id: Any): int {
  const mod: int = __var("gtts:events::owner")();
  let i: int = 0;
  while (i < cups.length) {
    if (isShort(id, 32) && cups[i].mod == mod && cups[i].id == id) {
      return i;
    }
    i = i + 1;
  }
  return -1;
}

export function define(spec: Any): Any {
  if (!isMap(spec)) {
    return bad("the championship must be an object");
  }
  const cup: Cup = new Cup();
  cup.mod = __var("gtts:events::owner")();
  if (!isShort(spec["id"], 32) || !__var("gtts:ui_state::validId")(spec["id"])) {
    return fail("invalid_id", "id must match [a-z0-9][a-z0-9_.-]{0,31}");
  }
  cup.id = spec["id"];
  if (!isShort(spec["name"], 64)) {
    return bad("name must be a text of 1 to 64 bytes");
  }
  cup.name = spec["name"];
  let wrong: string = takeRounds(cup, spec["rounds"]);
  if (wrong == "") {
    wrong = takePoints(cup, spec["points"]);
  }
  if (wrong == "") {
    wrong = takePrizes(cup, spec["prizes"]);
  }
  if (wrong == "") {
    wrong = takeAllowed(cup, spec["allowed"]);
  }
  if (wrong == "") {
    wrong = takeDrivers(cup, spec["drivers"]);
  }
  if (wrong != "") {
    return bad(wrong);
  }
  if (spec["entryFee"] != null) {
    const fee: Any = whole(spec["entryFee"], 0, 99000000);
    if (fee == null) {
      return bad("entryFee must be a whole number from 0 to 99000000");
    }
    cup.fee = fee;
  }
  const repeat: Any = spec["repeat"];
  if (repeat != null && !(isShort(repeat, 6) && (repeat == "once" || repeat == "always"))) {
    return bad("repeat must be once or always");
  }
  cup.once = repeat != "always" ? true : false;
  if ((spec["onRound"] != null && !host("core.callable", [spec["onRound"]])) ||
      (spec["onEnd"] != null && !host("core.callable", [spec["onEnd"]]))) {
    return fail("invalid_handler", "onRound and onEnd must be functions");
  }
  cup.onRound = spec["onRound"];
  cup.onEnd = spec["onEnd"];
  if (!listening) {
    listening = true;
    __var("gtts:events::onStop")(stopped as Any);
  }
  const at: int = indexOf(cup.id);
  if (at >= 0) {
    cups[at] = cup;
    return good(null);
  }
  let count: int = 0;
  let i: int = 0;
  while (i < cups.length) {
    count = cups[i].mod == cup.mod ? count + 1 : count;
    i = i + 1;
  }
  if (count >= MOST_CUPS) {
    return fail("too_many_championships", "a mod has at most 16 championships");
  }
  cups.push(cup);
  return good(null);
}

function unknown(): Any {
  return fail("unknown_championship", "the mod has defined no championship of this id");
}

// Why the career cannot be read or changed now, or nil.
function closed(): Any {
  if (__var("gtts:career::profile")() == null) {
    return __var("gtts:events::unavailable")();
  }
  return host("cup.ready", []) ? null : fail("unavailable", "the mods' data of this preset cannot be used; see the log");
}

export function open(id: Any): Any {
  const at: int = indexOf(id);
  if (at < 0) {
    return unknown();
  }
  const why: Any = closed() == null ? __var("gtts:launch::refused")() : closed();
  if (why != null) {
    return why;
  }
  return show(cups[at]);
}

export function standing(id: Any): Any {
  const at: int = indexOf(id);
  if (at < 0) {
    return unknown();
  }
  const why: Any = closed();
  if (why != null) {
    return why;
  }
  return good(view(cups[at], load(cups[at])));
}

export function reset(id: Any): Any {
  const at: int = indexOf(id);
  if (at < 0) {
    return unknown();
  }
  const why: Any = closed();
  if (why != null) {
    return why;
  }
  const race: Any = __var("gtts:launch::running")();
  if (race != null && race.cup != null && race.cup.id == cups[at].id && race.cup.mod == cups[at].mod) {
    return fail("race_in_progress", "a round of this championship is being driven");
  }
  const k: Kept = fresh();
  k.owed = load(cups[at]).owed;
  __var("gtts:career::changing")();
  store(cups[at], k);
  trace(cups[at], "reset");
  return good(null);
}
