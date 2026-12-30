// Tyre Lab: read the numbers a car drives with, change some of them, and look at what the tyres do then. The page with
// the sliders is in the menu; the numbers are set when the cars stand on the grid.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { show } from "gtts:hud";
import type { RectShape, Shape, TextShape } from "gtts:hud";
import { carSetup, setPhysics, telemetry } from "gtts:physics";
import type { CarPhysics, TyreModel } from "gtts:physics";
import { getObject, setObject } from "gtts:save";
import { openPage, registerMenuTile } from "gtts:ui";
import type { PageItem, SliderEvent } from "gtts:ui";

interface Lab {
  on: boolean;
  magic: boolean;
  stiffness: float; // b: how steeply the side force begins
  shape: float; // c: above 1 it falls after its top
  top: float; // d: the top, as a share of what the game's tyre holds
  relaxation: float; // metres until the force has built up
  springs: float; // a factor on the car's own
  lock: float; // the share of the torque the differential can pass to the slower wheel, in %
  steps: float; // of the race in a frame
}
let lab: Lab = { on: true, magic: true, stiffness: 9.0, shape: 1.4, top: 1.05, relaxation: 0.4, springs: 1.5, lock: 40.0, steps: 2.0 };

// ---- Changing the car.

// Step 1: a tyre by Pacejka's formula. `long` is along the wheel, `lat` across it; what is left out has its usual value.
function tyre(): TyreModel {
  if (!lab.magic) {
    return { kind: "game" };
  }
  return {
    kind: "magic",
    long: { b: lab.stiffness * 1.3, c: lab.shape, d: lab.top, e: 0.3 },
    lat: { b: lab.stiffness, c: lab.shape, d: lab.top, e: 0.0 },
    loadSensitivity: 0.1,
    relaxationLong: lab.relaxation * 0.5,
    relaxationLat: lab.relaxation,
  };
}

// Step 2: read what the car has, and work out the new numbers from that. A car without a driven front axle has no
// differential there: what is not there cannot be set.
function change(): void {
  const now = carSetup(0);
  if (!now.ok) {
    return;
  }
  const own = now.value;
  const front: float = own.suspension?.front?.spring ?? 20000.0;
  const rear: float = own.suspension?.rear?.spring ?? 20000.0;
  const lock = { accel: lab.lock / 100.0, decel: lab.lock / 200.0 };
  const mine: CarPhysics = {
    car: 0,
    tyres: { front: { model: tyre() }, rear: { model: tyre() } },
    // The damping ratio is worked out from the spring: the same ratio on a stiffer spring is a stronger damper.
    suspension: {
      front: { spring: front * lab.springs, dampingRatio: own.suspension?.front?.dampingRatio },
      rear: { spring: rear * lab.springs, dampingRatio: own.suspension?.rear?.dampingRatio },
    },
    differential: own.differential?.rear != null ? { rear: lock } : { front: lock },
  };
  // Step 3: set them. They hold until the race screen is left, also when the race is started again.
  const set = setPhysics({ stepsPerFrame: Math.round(lab.steps), cars: [mine] });
  log(set.ok ? "the car drives with the lab's numbers" : set.message);
}

// ---- Looking at the result: the side force of the front tyres, as a share of their load, over their slip angle.
const LEFT: float = 356.0;
const TOP: float = 70.0;
const WIDTH: float = 116.0;
const HEIGHT: float = 80.0;
const WIDEST: float = 15.0; // degrees at the right edge
const DOTS: int = 26;

const shapes: Shape[] = [];
const dots: RectShape[] = [];
let next: int = 0;
let frames: int = 0;

function build(): void {
  shapes.push({ shape: "rect", x: LEFT, y: TOP, width: WIDTH, height: HEIGHT, colour: "#00000080" });
  // Lines at 0 degrees and at no force.
  shapes.push({ shape: "rect", x: LEFT + WIDTH / 2.0, y: TOP, width: 0.5, height: HEIGHT, colour: "#ffffff40" });
  shapes.push({ shape: "rect", x: LEFT, y: TOP + HEIGHT / 2.0, width: WIDTH, height: 0.5, colour: "#ffffff40" });
  const words: TextShape = { shape: "text", x: LEFT + 3.0, y: TOP + 2.0, text: "side force / slip angle", size: 8, colour: "#c0c8d0" };
  shapes.push(words);
  for (let i = 0; i < DOTS; i++) {
    const dot: RectShape = { shape: "rect", x: LEFT, y: TOP, width: 0.1, height: 0.1, colour: "#ffcc00" };
    dots.push(dot);
    shapes.push(dot);
  }
}

// Every sixth frame the oldest dot goes to where the tyres are now.
function plot(): void {
  frames = frames + 1;
  if (frames % 6 != 0) {
    return;
  }
  const me = telemetry(0);
  if (!me.ok || me.value.speed < 5.0) {
    return;
  }
  const left = me.value.wheels[0];
  const right = me.value.wheels[1];
  const load: float = left.wheelLoad + right.wheelLoad;
  if (load < 100.0) {
    return;
  }
  const angle: float = Math.max(-WIDEST, Math.min(WIDEST, (left.slipAngle + right.slipAngle) / 2.0));
  const share: float = Math.max(-2.0, Math.min(2.0, (left.forceLat + right.forceLat) / load));
  const dot = dots[next];
  next = (next + 1) % DOTS;
  dot.x = LEFT + WIDTH / 2.0 + angle / WIDEST * (WIDTH / 2.0 - 2.0);
  dot.y = TOP + HEIGHT / 2.0 - share / 2.0 * (HEIGHT / 2.0 - 2.0);
  dot.width = 2.0;
  dot.height = 2.0;
  show("plot", shapes);
}

// ---- The page.
function slider(words: string, help: string, min: float, max: float, step: float, value: float, unit: string, take: (value: float) => void): PageItem {
  return { kind: "slider", text: words, help, min, max, step, value, unit, onChange: (event: SliderEvent) => {
    take(event.value);
    setObject("lab", lab);
  } };
}

function page(): void {
  openPage({
    title: "Tyre Lab",
    help: "Holds for your next race. A race with it counts for no record.",
    items: [
      { kind: "toggle", text: "Use the lab", on: lab.on, onChange: (event) => { lab.on = event.on; setObject("lab", lab); } },
      { kind: "toggle", text: "Magic Formula tyres", help: "Off: the game's own tyres", on: lab.magic, onChange: (event) => { lab.magic = event.on; setObject("lab", lab); } },
      slider("Stiffness (b)", "How steeply the force begins", 3.0, 25.0, 0.5, lab.stiffness, "", (value) => { lab.stiffness = value; }),
      slider("Shape (c)", "Above 1 the force falls after its top", 1.0, 1.9, 0.05, lab.shape, "", (value) => { lab.shape = value; }),
      slider("Top (d)", "1 is what the game's tyre holds", 0.5, 2.0, 0.05, lab.top, "", (value) => { lab.top = value; }),
      slider("Relaxation length", "Metres until the force has built up", 0.0, 1.0, 0.05, lab.relaxation, " m", (value) => { lab.relaxation = value; }),
      slider("Springs", "Times the car's own", 0.5, 4.0, 0.1, lab.springs, " x", (value) => { lab.springs = value; }),
      slider("Differential lock", "0: open, 100: locked", 0.0, 100.0, 5.0, lab.lock, " %", (value) => { lab.lock = value; }),
      slider("Steps in a frame", "More is finer, and more work for the PC", 1.0, 8.0, 1.0, lab.steps, "", (value) => { lab.steps = value; }),
    ],
  });
}

export function main(): void {
  const kept = getObject("lab");
  if (kept.ok) {
    lab = kept.value as Lab;
  }
  build();
  registerMenuTile({ id: "lab", title: "Tyre Lab", subtitle: "Tune, drive, look" });
  on("tile_press", () => page());
  on("settings_open", () => page());
  on("race_grid", (event) => {
    if (lab.on && !event.replay) {
      change();
    }
  });
  on("frame", (event) => {
    if (event.place != "menu" && lab.on) {
      plot();
    }
  });
}
