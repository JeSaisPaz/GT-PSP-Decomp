// Telemetry Overlay: how to read what the cars do and show it. Four steps: make the shapes once, ask telemetry() in
// each frame, put the numbers into the shapes, show them. Reading changes nothing, so the race counts as any other.
import { on } from "gtts:events";
import type { FramePayload } from "gtts:events";
import { hide, show } from "gtts:hud";
import type { RectShape, Shape, TextShape } from "gtts:hud";
import { key } from "gtts:input";
import { telemetry } from "gtts:physics";
import type { CarTelemetry } from "gtts:physics";

const LEFT: float = 8.0;
const TOP: float = 140.0;
const BAR: float = 26.0; // the height of a full bar

let on_: boolean = true;
let wasDown: boolean = false;
let frames: int = 0;

// Step 1: the shapes are made once. show() sees by itself which of their fields have changed, so a frame makes no new
// objects. A mod has 32 shapes: a frame, three for each wheel, two lines for the car, and a bar for each opponent.
const shapes: Shape[] = [];
const bars: RectShape[] = [];
const loads: TextShape[] = [];
const slips: TextShape[] = [];
const others: RectShape[] = [];

function rect(x: float, y: float, width: float, height: float, colour: string): RectShape {
  const made: RectShape = { shape: "rect", x, y, width, height, colour };
  shapes.push(made);
  return made;
}

function line(x: float, y: float, colour: string): TextShape {
  const made: TextShape = { shape: "text", x, y, text: "", size: 9, colour };
  shapes.push(made);
  return made;
}

rect(LEFT, TOP, 118.0, 86.0, "#00000080");
for (let i = 0; i < 4; i++) {
  // Front left, front right, rear left, rear right: the order of `wheels`.
  const x: float = LEFT + 4.0 + 57.0 * (i % 2);
  const y: float = TOP + (i < 2 ? 3.0 : 33.0);
  bars.push(rect(x, y, 6.0, BAR, "#40c040"));
  loads.push(line(x + 9.0, y, "#ffffff"));
  slips.push(line(x + 9.0, y + 11.0, "#c0c8d0"));
}
const forces: TextShape = line(LEFT + 4.0, TOP + 62.0, "#ffffff");
const body: TextShape = line(LEFT + 4.0, TOP + 73.0, "#c0c8d0");
for (let i = 0; i < 3; i++) {
  others.push(rect(LEFT + 92.0 + 8.0 * i, TOP + 64.0, 5.0, 1.0, "#40c040"));
}

// `used` is the share of its grip a tyre is asked for: green rolls easily, yellow is near its limit, red slides.
function light(used: float): string {
  return used < 0.8 ? "#40c040" : used < 1.0 ? "#e0c020" : "#e04030";
}

function round(value: float, digits: int): string {
  const by: float = digits == 1 ? 10.0 : 100.0;
  return `${Math.round(value * by) / by}`;
}

// A bar that grows from its lower end.
function fill(bar: RectShape, foot: float, height: float, used: float): void {
  const part: float = Math.min(used, 1.0) * height;
  bar.height = Math.max(part, 1.0);
  bar.y = foot - bar.height;
  bar.colour = light(used);
}

// Step 3: the player's car. All numbers are in SI units, angles in degrees.
function mine(car: CarTelemetry): void {
  for (let i = 0; i < 4; i++) {
    const wheel = car.wheels[i];
    fill(bars[i], TOP + (i < 2 ? 3.0 : 33.0) + BAR, BAR, wheel.used);
    // Texts are drawn anew when they change: whole numbers change less often.
    loads[i].text = wheel.onGround ? `${Math.round(wheel.wheelLoad / 9.8)} kg` : "in the air";
    slips[i].text = `${Math.round(wheel.slipAngle)}° ${Math.round(wheel.slipRatio * 100.0)} %`;
  }
  forces.text = `${round(car.gLat, 1)} g  ${round(car.gLong, 1)} g`;
  body.text = `roll ${round(car.roll, 1)}°`;
}

function frame(event: FramePayload): void {
  if (event.place == "menu") {
    return;
  }
  const down: boolean = key("F6");
  if (down && !wasDown) {
    on_ = !on_;
    hide("tyres");
  }
  wasDown = down;
  if (!on_) {
    return;
  }
  // Step 2: ask for the car. It is refused before the cars are on the course, so look at `ok` first.
  const me = telemetry(0);
  if (!me.ok) {
    return;
  }
  // What a frame shows need not be new in each: every third one is enough for numbers, and leaves time for other mods.
  frames = frames + 1;
  if (frames % 3 == 0) {
    mine(me.value);
  }
  // The opponents are car 1 to 3; a race may have fewer.
  for (let i = 0; i < 3; i++) {
    const other = telemetry(i + 1);
    let most: float = 0.0;
    if (other.ok) {
      for (const wheel of other.value.wheels) {
        most = Math.max(most, wheel.used);
      }
    }
    fill(others[i], TOP + 82.0, 18.0, most);
  }
  // Step 4.
  show("tyres", shapes);
}

export function main(): void {
  on("frame", frame);
  on("race_grid", () => {
    frames = 0;
  });
}
