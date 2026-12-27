// Benchmark: the tile on the second page of the main menu, its pages, and, in the second game that measures
// (runtime/native/bench.hpp), the three runs. There the game is new, everything goes by the game's own time, and the
// same inputs give the same frames on every PC.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { car, launchRace } from "gtts:gameplay";
import { hide, show } from "gtts:hud";
import { ask, closePage, openPage, registerMenuTile, text, updatePage } from "gtts:ui";
import type { PageItem, Shape } from "gtts:ui";

// The program's side of the benchmark; what it answers depends on what is asked.
function bench<T>(args: (string | int | boolean)[]): T {
  return __var("gtts:events::host")("bench", args) as T;
}

interface Job {
  runs: string[];
  leftWords: string;
}

// ---- The runs ---------------------------------------------------------------------------------------------
// The menu run: at which frame of it what is pressed. Into Single Player, its choice of courses, one course and back
// to the main menu (Circle goes to the screen's Back, Cross takes it), then to its second page and back.
const kFlight: [int, string][] = [
  [240, "left"], [280, "left"], [340, "cross"], [1000, "right"], [1060, "right"], [1120, "cross"],
  [1700, "right"], [1760, "right"], [1820, "cross"], [2300, "circle"], [2360, "cross"], [2700, "circle"],
  [2950, "circle"], [3010, "cross"], [3320, "R"], [3520, "L"],
];

// The race: Tokyo R246, one lap, the player's car behind three others.
const kRace = {
  courseId: "akasaka_ps2",
  laps: 1,
  playerCarId: "r34_gtr_v_99",
  opponents: [{ carId: "viper_gts_99", aiSkill: 40 }, { carId: "rx7_rs_00", aiSkill: 40 }, { carId: "s2000_99", aiSkill: 40 }],
};

let runs: string[] = [];
let step: string = "title";
let frames: int = 0;
let menu: string = "";
let finished: boolean = false;
// "About {1} min left", in the player's language: shown over a run on a PC that is slow enough to need it.
let leftWords: string = "";

// The player's car drives the way the first other car went, at its speed: the game has no driver for the player.
class Point {
  x: float = 0;
  z: float = 0;
  distance: float = 0;
  speed: float = 0;
}
let trail: Point[] = [];
let aim: int = 0;

function drive(): void {
  const mine = car(0);
  const lead = car(1);
  if (!mine.ok || !lead.ok) {
    return;
  }
  const me = mine.value;
  const it = lead.value;
  if (trail.length == 0 || it.distance > trail[trail.length - 1].distance + 5) {
    const point = new Point();
    point.x = it.x;
    point.z = it.z;
    point.distance = it.distance;
    point.speed = it.speedKmh;
    trail.push(point);
  }
  const want = me.distance + 6 + me.speedKmh / 6;
  while (aim + 1 < trail.length && trail[aim].distance < want) {
    aim += 1;
  }
  const to = trail[aim];
  const dx = to.x - me.x;
  const dz = to.z - me.z;
  const fx = -Math.sin(me.heading);
  const fz = -Math.cos(me.heading);
  const turn = Math.atan2(fx * dz - fz * dx, fx * dx + fz * dz);
  const lx = Math.round(128 + Math.max(-1, Math.min(1, turn * 3)) * 127);
  // Its speed there, a little more: the car has to stay with it.
  const speed = Math.max(to.speed * 1.05, 60);
  let accel = 255;
  let brake = 0;
  if (me.speedKmh > speed + 12) {
    accel = 0;
    brake = 255;
  } else if (me.speedKmh > speed) {
    accel = 100;
  }
  if (frames % 600 == 0) {
    log(`bench drive ${me.distance} ${me.speedKmh} lead ${it.distance} ${it.speedKmh} off ${me.offTrack}`);
  }
  bench<null>(["drive", lx, accel, brake]);
}

function showLeft(): void {
  if (frames % 60 != 0) {
    return;
  }
  const seconds = bench<int>(["left"]);
  if (seconds < 0) {
    hide("left");
    return;
  }
  const words = leftWords.replace("{1}", `${Math.ceil(seconds / 60.0)}`);
  show("left", [{ shape: "text", x: 240, y: 200, text: words, size: 14, colour: "#ffffff", align: "centre" }]);
}

function next(to: string): void {
  log(`bench: ${to}`);
  step = to;
  frames = 0;
}

function launch(): void {
  const made = launchRace(kRace);
  if (!made.ok) {
    bench<null>(["fail", made.message]);
    return;
  }
  next("grid");
}

function frame(): void {
  frames += 1;
  if (frames == 60 * 600) {
    bench<null>(["fail", `stuck at ${step} on ${menu}`]);
  }
  switch (step) {
    case "title":
      // Through the title screen to the main menu of the new game, and past its first save.
      if (menu == "GTTopRoot") {
        next("settle");
      } else if (frames % 180 == 0) {
        bench<null>(["press", "start"]);
      }
      break;
    case "settle":
      if (frames < 1200) {
        break;
      }
      if (runs.includes("menu")) {
        bench<null>(["begin", "menu"]);
        next("menu");
      } else {
        launch();
      }
      break;
    case "menu":
      for (const [at, button] of kFlight) {
        if (at == frames) {
          bench<null>(["press", button]);
        }
      }
      if (!bench<boolean>(["measuring"])) {
        if (runs.includes("race")) {
          launch();
        } else {
          bench<null>(["done"]);
        }
      }
      break;
    case "grid":
      // The race's page: its start button has the focus.
      if (menu == "QuickArcadeRoot" && frames % 300 == 0) {
        bench<null>(["press", "cross"]);
      }
      break;
    case "race":
      drive();
      showLeft();
      if (!bench<boolean>(["measuring"])) {
        if (!runs.includes("replay")) {
          bench<null>(["done"]);
        } else {
          // The rest of the race is only driven to get to its replay: it is not drawn.
          bench<null>(["draw", false]);
        }
      }
      if (finished && !bench<boolean>(["measuring"])) {
        bench<null>(["drive", 128, 0, 0]);
        next("finished");
      }
      break;
    case "finished":
      // The result of the race: its button goes to the replay.
      if (frames % 300 == 0) {
        bench<null>(["press", "cross"]);
      }
      break;
    case "replay":
      showLeft();
      if (!bench<boolean>(["measuring"])) {
        bench<null>(["done"]);
      }
      break;
    default:
      break;
  }
}

function measure(job: Job): void {
  runs = job.runs;
  leftWords = job.leftWords;
  on("menu_open", (event) => {
    menu = event.menuId;
    log(`bench menu ${menu} at ${frames}`);
  });
  on("race_grid", (event) => {
    log(`bench grid replay ${event.replay}`);
    if (step == "grid" && !event.replay) {
      bench<null>(["begin", "race"]);
      next("race");
    } else if (step == "finished" && event.replay) {
      bench<null>(["draw", true]);
      bench<null>(["begin", "replay"]);
      next("replay");
    }
  });
  on("race_finish", (event) => {
    log(`bench finish car ${event.car} ${event.timeMs}`);
    if (event.car == 0) {
      finished = true;
    }
  });
  on("frame", frame);
}

// ---- The pages --------------------------------------------------------------------------------------------
interface Run {
  name: string;
  fps: float;
  low1: float;
  low01: float;
  longest: float;
  seconds: float;
  cpu: float;
  gpu: float;
  curve: float[];
  peak: float[];
  frames: int;
  cut: boolean;
}

interface Settings {
  enhanced: boolean;
  width: int;
  height: int;
  antialiasing: int;
  anisotropy: int;
  upscale: int;
  hdArt: boolean;
  hdPack: boolean;
  colourGrade: boolean;
  bloom: boolean;
  vignette: boolean;
  clearAir: boolean;
}

interface Tried {
  level: int;
  fps: float;
  low1: float;
  height: int;
}

interface Result {
  date: string;
  mode: string;
  version: string;
  cpu: string;
  os: string;
  graphics: string;
  driver: string;
  settings: Settings;
  runs: Run[];
  tried: Tried[] | null;
  offer: int | null;
}

// A step of "find the best settings" holds when its slowest 1 % reach this (bench.cpp, kHolds).
const kHolds = 72;
// The benchmark's page while it is open, and whether a run of it is being waited for.
let mainPage: string = "";
let waiting: boolean = false;

function results(): Result[] {
  return bench<Result[]>(["results"]);
}

function modeName(mode: string): string {
  return text(mode == "mine" ? "modeMine" : mode == "standard" ? "modeStandard" : "modeFind");
}

function onOff(value: boolean): string {
  return text(value ? "on" : "off");
}

// The settings in a few words, for one line of the list.
function short(s: Settings): string {
  if (!s.enhanced) {
    return text("original");
  }
  const aa = ["", " FXAA", " SMAA"][s.antialiasing];
  return s.anisotropy > 1 ? `${s.height}p${aa} ${s.anisotropy}x` : `${s.height}p${aa}`;
}

// The settings, one line each.
function settingRows(s: Settings): string[][] {
  const rows: string[][] = [
    [text("renderer"), text(s.enhanced ? "enhanced" : "original")],
    [text("resolution"), `${s.width} x ${s.height}`],
  ];
  if (s.enhanced) {
    rows.push([text("antialiasing"), s.antialiasing == 0 ? text("off") : s.antialiasing == 1 ? "FXAA" : "SMAA"]);
    rows.push([text("anisotropy"), s.anisotropy > 1 ? `${s.anisotropy}x` : text("off")]);
    rows.push([text("upscale"), text(s.upscale == 0 ? "off" : s.upscale == 1 ? "upscaleText" : "upscaleAll")]);
    rows.push([text("hdArt"), onOff(s.hdArt)]);
    rows.push([text("hdPack"), onOff(s.hdPack)]);
    const effects: string[] = [];
    if (s.colourGrade) {
      effects.push(text("colourGrade"));
    }
    if (s.bloom) {
      effects.push(text("bloom"));
    }
    if (s.vignette) {
      effects.push(text("vignette"));
    }
    if (s.clearAir) {
      effects.push(text("clearAir"));
    }
    rows.push([text("effects"), effects.length == 0 ? text("off") : effects.join(", ")]);
  }
  return rows;
}

// The curve of a run: a bar for every 1/56 of it, as high as its frames took on average.
function curve(run: Run, scale: float): Shape[] {
  const shapes: Shape[] = [
    { shape: "rect", x: 0, y: 0, width: 440, height: 120, colour: "#00000080" },
    { shape: "text", x: 2, y: 0, text: text("scale", [scale.toFixed(1)]), size: 10, colour: "#a0a0a0" },
  ];
  for (let i = 0; i < run.curve.length; i++) {
    const high = Math.max(1, Math.min(1, run.curve[i] / scale) * 100);
    shapes.push({ shape: "rect", x: 3 + i * 7.8, y: 120 - high, width: 6, height: high, colour: run.peak[i] > 16.7 ? "#ffa030" : "#40a8ff" });
  }
  // The line of 60 pictures a second, over the bars.
  if (scale >= 16.7) {
    shapes.push({ shape: "rect", x: 0, y: 120 - 16.7 / scale * 100, width: 440, height: 1, colour: "#ffffff" });
  }
  return shapes;
}

// One run's curve at a time, chosen at the top; the three share the scale.
function openCurves(r: Result): void {
  let highest: float = 0;
  for (const run of r.runs) {
    for (const ms of run.curve) {
      highest = Math.max(highest, ms);
    }
  }
  const names: string[] = [];
  for (const run of r.runs) {
    names.push(text(run.name));
  }
  let page: string = "";
  const opened = openPage({
    title: text("frameTimes"),
    help: text("curveHelp"),
    items: [
      {
        kind: "choice", id: "run", text: text("run"), options: names, index: 0, onChange: (event) => {
          updatePage(page, { items: [{ id: "curve", draw: curve(r.runs[event.index], highest * 1.1) }] });
        },
      },
      { kind: "canvas", id: "curve", width: 440, height: 120, draw: curve(r.runs[0], highest * 1.1) },
      { kind: "button", text: text("done"), onPress: () => closePage() },
    ],
  });
  page = opened.ok ? opened.value : "";
}

function openTimes(r: Result): void {
  const rows: string[][] = [];
  for (const run of r.runs) {
    rows.push([text(run.name), run.longest.toFixed(1), run.cpu.toFixed(2), run.gpu < 0 ? "-" : run.gpu.toFixed(2)]);
  }
  openPage({
    title: text("times"),
    items: [
      { kind: "heading", text: text("msUnit") },
      { kind: "table", head: [text("run"), text("longest"), text("processor"), text("graphicsTime")], rows: rows },
      { kind: "button", text: text("done"), onPress: () => closePage() },
    ],
  });
}

function openPc(r: Result): void {
  openPage({
    title: text("pc"),
    items: [
      {
        kind: "table",
        rows: [
          [text("processor"), r.cpu],
          [text("graphics"), r.graphics],
          [text("driver"), r.driver == "" ? "-" : r.driver],
          [text("system"), r.os],
          [text("version"), r.version],
        ],
      },
      { kind: "button", text: text("done"), onPress: () => closePage() },
    ],
  });
}

function openSettings(s: Settings): void {
  openPage({
    title: text("settings"),
    items: [
      { kind: "table", rows: settingRows(s) },
      { kind: "button", text: text("done"), onPress: () => closePage() },
    ],
  });
}

// What "find the best settings" tried, and its offer. Nothing changes without a yes.
function openBest(r: Result, index: int): void {
  const tried = r.tried ?? [];
  const offer = r.offer ?? -1;
  const rows: string[][] = [];
  for (const t of tried) {
    rows.push([text(`level${t.level}`), `${t.height}p`, t.fps.toFixed(0), t.low1.toFixed(0), text(t.low1 >= kHolds ? "yes" : "no")]);
  }
  const items: PageItem[] = [
    { kind: "label", text: offer < 0 ? text("bestNone") : text("bestFound", [text(`level${offer}`)]) },
    { kind: "table", head: [text("settingsColumn"), text("resolution"), text("average"), text("low1"), text("holds")], rows: rows,
      marked: offer < 0 ? -1 : tried.length - 1 },
  ];
  if (offer >= 0) {
    // The last one tried is the one offered: the result's settings are its.
    items.push({ kind: "button", id: "what", text: text("settings"), onPress: () => openSettings(r.settings) });
    items.push({
      kind: "button", id: "use", text: text("use"), onPress: () => {
        ask({
          text: text("useSure", [text(`level${offer}`)]),
          buttons: [text("yes"), text("no")],
          onAnswer: (answer) => {
            if (answer.button == 0) {
              const saved = bench<boolean>(["apply", index]);
              ask({ text: text(saved ? "used" : "useFailed"), buttons: [text("ok")] });
            }
          },
        });
      },
    });
  }
  items.push({ kind: "button", text: text("done"), onPress: () => closePage() });
  openPage({ title: text("best"), items: items });
}

function openResult(index: int): void {
  const r = results()[index];
  const rows: string[][] = [];
  for (const run of r.runs) {
    rows.push([text(run.name), run.fps.toFixed(1), run.low1.toFixed(1), run.low01.toFixed(1)]);
  }
  const items: PageItem[] = [
    { kind: "heading", text: text("fpsUnit") },
    { kind: "table", head: [text("run"), text("average"), text("low1"), text("low01")], rows: rows },
  ];
  if (r.mode == "find") {
    items.push({ kind: "button", id: "best", text: text("best"), onPress: () => openBest(r, index) });
  }
  for (const run of r.runs) {
    if (run.cut) {
      items.push({ kind: "label", text: text("cut", [text(run.name), `${run.frames}`]) });
    }
  }
  items.push({ kind: "button", id: "curves", text: text("frameTimes"), onPress: () => openCurves(r) });
  items.push({ kind: "button", id: "times", text: text("times"), onPress: () => openTimes(r) });
  items.push({ kind: "button", id: "pc", text: text("pc"), onPress: () => openPc(r) });
  items.push({ kind: "button", id: "settings", text: text("settings"), onPress: () => openSettings(r.settings) });
  let page: string = "";
  items.push({
    kind: "button", id: "copy", text: text("copy"), onPress: () => {
      const copied = bench<boolean>(["copy", index]);
      updatePage(page, { items: [{ id: "copy", value: text(copied ? "copied" : "copyFailed") }] });
    },
  });
  items.push({ kind: "button", text: text("done"), onPress: () => closePage() });
  const opened = openPage({ title: text("result"), subtitle: `${r.date}  ${modeName(r.mode)}`, items: items, columns: 2 });
  page = opened.ok ? opened.value : "";
}

// One line for each earlier result, to compare them.
function openHistory(): void {
  const rows: string[][] = [];
  for (const r of results()) {
    let menu = "-";
    let race = "-";
    let replay = "-";
    let low = "-";
    for (const run of r.runs) {
      if (run.name == "menu") {
        menu = run.fps.toFixed(0);
      } else if (run.name == "race") {
        race = run.fps.toFixed(0);
        low = run.low1.toFixed(0);
      } else {
        replay = run.fps.toFixed(0);
      }
    }
    rows.push([r.date.substring(5), r.mode == "mine" ? short(r.settings) : modeName(r.mode), menu, race, low, replay]);
  }
  openPage({
    title: text("history"),
    help: text("historyHelp"),
    items: [
      {
        kind: "table",
        head: [text("date"), text("settingsColumn"), text("menu"), text("race"), text("raceLow"), text("replay")],
        rows: rows,
        onPress: (event) => openResult(event.row),
      },
      { kind: "button", text: text("done"), onPress: () => closePage() },
    ],
  });
}

function start(mode: string): void {
  // How long it took the last time, when there was one of all three runs.
  let minutes = 0;
  for (const r of results()) {
    if (minutes == 0 && r.runs.length == 3) {
      let seconds = 0.0;
      for (const run of r.runs) {
        seconds += run.seconds;
      }
      // The menus before the runs and the rest of the race come on top.
      minutes = Math.ceil((seconds * 1.6 + 30) / 60);
    }
  }
  ask({
    title: modeName(mode),
    text: minutes == 0 || mode == "find" ? text("confirm") : text("confirmTime", [`${minutes}`]),
    buttons: [text("startNow"), text("cancel")],
    onAnswer: (answer) => {
      if (answer.button == 0 && bench<boolean>(["start", mode, text("left")])) {
        waiting = true;
      }
    },
  });
}

function openBenchmark(): void {
  const count = results().length;
  const opened = openPage({
    title: text("title"),
    items: [
      { kind: "label", text: text("about") },
      { kind: "button", id: "mine", text: text("mine"), help: text("mineHelp"), onPress: () => start("mine") },
      { kind: "button", id: "standard", text: text("standard"), help: text("standardHelp"), onPress: () => start("standard") },
      { kind: "button", id: "find", text: text("find"), help: text("findHelp"), onPress: () => start("find") },
      { kind: "button", id: "history", text: text("history"), value: `${count}`, disabled: count == 0, onPress: () => openHistory() },
      { kind: "label", text: text("breakOff") },
    ],
  });
  mainPage = opened.ok ? opened.value : "";
}

// The program ran the benchmark between two frames: what came of it.
function ran(): void {
  const state = bench<string>(["state"]);
  if (state == "") {
    return;
  }
  waiting = false;
  if (state != "done") {
    ask({ text: text(state == "stopped" ? "stopped" : state == "nocard" ? "noCard" : "failed"), buttons: [text("ok")] });
    return;
  }
  const count = results().length;
  updatePage(mainPage, { items: [{ id: "history", value: `${count}`, disabled: false }] });
  openResult(0);
}

export function main(): void {
  const job = bench<Job | null>(["job"]);
  if (job != null) {
    measure(job);
    return;
  }
  const tile = registerMenuTile({ id: "benchmark", title: text("title"), picture: "tile" });
  if (!tile.ok) {
    log(tile.message);
  }
  on("tile_press", (press) => {
    if (press.tileId == "benchmark") {
      openBenchmark();
    }
  });
  on("frame", () => {
    if (waiting) {
      ran();
    }
  });
}
