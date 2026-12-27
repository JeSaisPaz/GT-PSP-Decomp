// The race engineer: a few small lines beside the road, in the letters of the game's own lap times, a word and a sound
// for a best lap, and a page where the player chooses what he wants. The shapes are made once per race; after that only
// their texts change, and only when there is something new.
import { on } from "gtts:events";
import type { LapPayload, SectorPayload } from "gtts:events";
import { car, race } from "gtts:gameplay";
import { hide, message, show } from "gtts:hud";
import type { Shape, TextShape } from "gtts:hud";
import { getObject, setObject } from "gtts:save";
import { playSound } from "gtts:sound";
import { every, formatTime } from "gtts:time";
import { openPage, registerMenuTile, text } from "gtts:ui";
import type { PageItem } from "gtts:ui";

interface Settings {
  gaps: boolean;
  sectors: boolean;
  laps: boolean;
  word: boolean;
  sounds: boolean;
  place: int;  // at the right edge: 0 under the lap times, 1 in the middle, 2 above the meters
}

const WHITE: string = "#ffffff";
const LABEL: string = "#d4d9de";
const BEST: string = "#7fe3d4";  // the game writes records in this colour
const NOTHING: string = "-";
const PANEL: string = "#0000004d";  // as faint as the panel of the game's own meters
const LINE: float = 12.0;
const LEFT: float = 312.0;

let settings: Settings = { gaps: true, sectors: true, laps: true, word: true, sounds: true, place: 0 };

let driving: boolean = false;
let odd: boolean = false;
let shapes: Shape[] = [];
let ahead: TextShape = line(0.0, 0.0, "", WHITE, "left");
let behind: TextShape = ahead;
let sectorName: TextShape = ahead;
let sectorLast: TextShape = ahead;
let sectorBest: TextShape = ahead;
let lapLast: TextShape = ahead;
let lapBest: TextShape = ahead;

let follower: int = 0;  // the car that was on the next place when we last looked
let sectorTimes: int[] = [];  // the player's best of each sector in this race
let lastSector: int = 0;
let oneSector: boolean = false;  // on a course of one sector its time is the lap's, and its row goes
let bestLap: int = 0;

function line(x: float, y: float, words: string, colour: string, align: "left" | "right"): TextShape {
  return { shape: "text", x, y, text: words, size: 10, colour, align };
}

function add(x: float, y: float, words: string, colour: string, align: "left" | "right"): TextShape {
  const made = line(x, y, words, colour, align);
  shapes.push(made);
  return made;
}

// Two columns of times beside their names, and the gaps above them. What is switched off takes no room.
function build(): void {
  const middle: float = LEFT + 104.0;
  const right: float = LEFT + 158.0;
  const sectors: boolean = settings.sectors && !oneSector;
  const table: int = (sectors ? 1 : 0) + (settings.laps ? 1 : 0);
  const rows: int = (settings.gaps ? 2 : 0) + table + (table > 0 ? 1 : 0);
  const height: float = LINE * rows + 5.0;
  let y: float = settings.place == 0 ? 68.0 : settings.place == 1 ? 145.0 - height / 2.0 : 222.0 - height;
  shapes = [];
  if (rows == 0) {
    return;
  }
  shapes.push({ shape: "rect", x: LEFT - 5.0, y, width: 168.0, height, colour: PANEL });
  y = y + 1.0;
  if (settings.gaps) {
    add(LEFT, y, text("ahead"), LABEL, "left");
    ahead = add(right, y, NOTHING, WHITE, "right");
    add(LEFT, y + LINE, text("behind"), LABEL, "left");
    behind = add(right, y + LINE, NOTHING, WHITE, "right");
    y = y + LINE * 2.0;
  }
  if (table > 0) {
    add(middle, y, text("last"), LABEL, "right");
    add(right, y, text("best"), LABEL, "right");
    y = y + LINE;
  }
  if (sectors) {
    sectorName = add(LEFT, y, text("sector", ["1"]), LABEL, "left");
    sectorLast = add(middle, y, NOTHING, WHITE, "right");
    sectorBest = add(right, y, NOTHING, WHITE, "right");
    y = y + LINE;
  }
  if (settings.laps) {
    add(LEFT, y, text("lap"), LABEL, "left");
    lapLast = add(middle, y, NOTHING, WHITE, "right");
    lapBest = add(right, y, NOTHING, WHITE, "right");
  }
}

function draw(): void {
  if (driving && shapes.length > 0) {
    show("box", shapes);
  }
}

// Tenths are enough at speed: 1.2, and minutes for a car that is a lap away.
function gap(ms: int): string {
  if (ms <= 0) {
    return NOTHING;
  }
  if (ms >= 60000) {
    return formatTime(ms);
  }
  const tenths: int = Math.round(ms / 100.0);
  const rest: int = tenths % 10;
  return `${(tenths - rest) / 10}.${rest}`;
}

function gapAhead(): int {
  const me = car(0);
  return me.ok && me.value.position > 1 ? me.value.gapAheadMs : 0;
}

// The gap behind is the one the car on the next place has to us.
function gapBehind(): int {
  const me = car(0);
  const now = race();
  if (!me.ok || !now.ok) {
    return 0;
  }
  const place: int = me.value.position + 1;
  for (let i = 0; i < now.value.cars; i++) {
    const at: int = (follower + i) % now.value.cars;
    const other = car(at);
    if (other.ok && other.value.position == place) {
      follower = at;
      return other.value.gapAheadMs;
    }
  }
  return 0;
}

// Twice a second each gap is looked at, never both in one frame.
function look(): void {
  if (!driving || !settings.gaps) {
    return;
  }
  odd = !odd;
  const shape: TextShape = odd ? ahead : behind;
  const words: string = gap(odd ? gapAhead() : gapBehind());
  if (shape.text != words) {
    shape.text = words;
    draw();
  }
}

function sound(name: string): void {
  if (settings.sounds) {
    playSound(`sounds/${name}.wav`, 0.7);
  }
}

function onSector(sector: SectorPayload): void {
  const at: int = sector.sector - 1;
  while (sectorTimes.length <= at) {
    sectorTimes.push(0);
  }
  const before: int = sectorTimes[at];
  const better: boolean = before == 0 || sector.timeMs < before;
  if (better) {
    sectorTimes[at] = sector.timeMs;
  }
  lastSector = sector.sector;
  if (!settings.sectors || oneSector) {
    return;
  }
  sectorName.text = text("sector", [`${sector.sector}`]);
  sectorLast.text = formatTime(sector.timeMs);
  sectorLast.colour = better && before > 0 ? BEST : WHITE;
  sectorBest.text = formatTime(sectorTimes[at]);
  draw();
  if (better && before > 0) {
    sound("sector");
  }
}

function onLap(lap: LapPayload): void {
  const better: boolean = lap.valid && (bestLap == 0 || lap.timeMs < bestLap);
  const first: boolean = bestLap == 0;
  if (better) {
    bestLap = lap.timeMs;
  }
  if (lastSector == 1 && !oneSector) {
    oneSector = true;
    build();
  }
  if (settings.laps) {
    lapLast.text = formatTime(lap.timeMs);
    lapLast.colour = better && !first ? BEST : WHITE;
    lapBest.text = bestLap > 0 ? formatTime(bestLap) : NOTHING;
  }
  draw();
  if (better && !first) {
    if (settings.word) {
      message(text("bestLap", [formatTime(lap.timeMs)]), 4.0);
    }
    sound("best");
  }
}

function keep(): void {
  setObject("settings", settings);
}

function page(): void {
  const items: PageItem[] = [
    { kind: "heading", text: text("shown") },
    { kind: "toggle", text: text("gaps"), help: text("gapsHelp"), on: settings.gaps, onChange: (event) => { settings.gaps = event.on; keep(); } },
    { kind: "toggle", text: text("sectors"), help: text("sectorsHelp"), on: settings.sectors, onChange: (event) => { settings.sectors = event.on; keep(); } },
    { kind: "toggle", text: text("laps"), help: text("lapsHelp"), on: settings.laps, onChange: (event) => { settings.laps = event.on; keep(); } },
    {
      kind: "choice", text: text("place"), help: text("placeHelp"), options: [text("top"), text("middle"), text("bottom")],
      index: settings.place, onChange: (event) => { settings.place = event.index; keep(); },
    },
    { kind: "heading", text: text("said") },
    { kind: "toggle", text: text("word"), help: text("wordHelp"), on: settings.word, onChange: (event) => { settings.word = event.on; keep(); } },
    { kind: "toggle", text: text("sounds"), help: text("soundsHelp"), on: settings.sounds, onChange: (event) => { settings.sounds = event.on; keep(); sound("best"); } },
  ];
  openPage({ title: text("name"), help: text("help"), items });
}

export function main(): void {
  const kept = getObject("settings");
  if (kept.ok) {
    settings = kept.value as Settings;
  }
  registerMenuTile({ id: "engineer", title: text("name"), subtitle: text("tile"), picture: "headset" });
  on("tile_press", () => page());

  on("race_grid", (event) => {
    driving = false;
    hide("box");
    if (!event.replay) {
      sectorTimes = [];
      lastSector = 0;
      oneSector = false;
      bestLap = 0;
      follower = 0;
      build();
    }
  });
  on("race_go", (event) => {
    driving = !event.replay;
    draw();
  });
  on("sector", (event) => {
    if (driving && event.car == 0) {
      onSector(event);
    }
  });
  on("lap", (event) => {
    if (driving && event.car == 0) {
      onLap(event);
    }
  });
  every(250.0, () => look());
}
