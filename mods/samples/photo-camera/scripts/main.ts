// Photo Camera: a camera that circles the player's car in a race and its replay, and another light on the course. The
// page with its sliders is in the menu; what is set there is kept for the preset.
import { resetCamera, setCamera } from "gtts:camera";
import { on } from "gtts:events";
import type { FramePayload, TilePressPayload } from "gtts:events";
import { car } from "gtts:gameplay";
import { resetParts, setPart } from "gtts:hud";
import { key } from "gtts:input";
import { resetPhysics, setPhysics } from "gtts:physics";
import { setScene } from "gtts:scene";
import type { SceneChange } from "gtts:scene";
import { getInt, setInt } from "gtts:save";
import { openPage, registerMenuTile, text } from "gtts:ui";

// The light of the course itself, and four others.
const lights: string[] = ["own", "evening", "blue", "fog", "night"];
const scenes: { [light: string]: SceneChange } = {
  evening: { sun: "#ffb060", ambient: "#806058", fog: "#d89060", fogStart: 100, fogEnd: 2500, sky: "#ffb070" },
  blue: { sun: "#8090c0", ambient: "#505878", fog: "#404a70", fogStart: 0, fogEnd: 900, sky: "#5060a0" },
  fog: { sun: "#a0a0a0", ambient: "#808488", fog: "#b8bcc4", fogStart: 0, fogEnd: 160, sky: "#b0b4bc" },
  night: { sun: "#404468", ambient: "#20202c", fog: "#000010", fogStart: -60, fogEnd: 220, sky: "#202848" },
};

// Whole numbers, so that each can be kept as one: metres and height in tenths, the others as they are.
const settings: { [name: string]: int } = { light: 1, distance: 60, height: 15, fov: 45, turn: 12, replay: 1, slow: 1 };

let on_: boolean = false;
let angle: float = 0.6; // around the car, in radians
let away: float = 6.0;
let above: float = 1.5;
let wasDown: boolean = false;
let place: string = "menu";

function keep(name: string, value: int): void {
  settings[name] = value;
  setInt(name, value);
}

function switchOn(replay: boolean): void {
  on_ = true;
  away = settings.distance / 10.0;
  above = settings.height / 10.0;
  setPart("all", { visible: false });
  if (replay && settings.slow == 1) {
    // Only in a replay: in the race itself this would cost the record.
    setPhysics({ gameSpeed: 0.3 });
  }
}

function switchOff(): void {
  on_ = false;
  resetCamera();
  resetParts();
  resetPhysics();
}

// How far a pair of keys moves something in this frame: `less` one way, `more` the other.
function moved(less: string, more: string, perSecond: float, deltaMs: float): float {
  return ((key(more) ? 1.0 : 0.0) - (key(less) ? 1.0 : 0.0)) * perSecond * deltaMs / 1000.0;
}

function follow(deltaMs: float): void {
  const me = car(0);
  if (!me.ok) {
    return;
  }
  angle += settings.turn * Math.PI / 180.0 * deltaMs / 1000.0 + moved("j", "l", 1.5, deltaMs);
  away = Math.min(40.0, Math.max(2.5, away + moved("u", "o", 6.0, deltaMs)));
  above = Math.min(20.0, Math.max(0.3, above + moved("k", "i", 3.0, deltaMs)));
  const at = me.value;
  setCamera({
    x: at.x + Math.sin(angle) * away,
    y: at.y + above,
    z: at.z + Math.cos(angle) * away,
    lookX: at.x,
    lookY: at.y + 0.5,
    lookZ: at.z,
    fov: settings.fov * 1.0,
  });
}

function frame(event: FramePayload): void {
  if (event.place != place) {
    place = event.place;
    if (on_ && place == "menu") {
      on_ = false;
    }
    if (place == "replay" && settings.replay == 1 && !on_) {
      switchOn(true);
    }
  }
  if (place == "menu") {
    return;
  }
  const down = key("f7");
  if (down && !wasDown) {
    if (on_) {
      switchOff();
    } else {
      switchOn(place == "replay");
    }
  }
  wasDown = down;
  if (on_) {
    follow(event.deltaMs);
  }
}

function page(): void {
  openPage({
    title: text("name"),
    subtitle: text("subtitle"),
    help: text("keys"),
    items: [
      {
        kind: "choice", id: "light", text: text("light"), help: text("lightHelp"),
        options: lights.map((name: string): string => text(name)), index: settings.light,
        onChange: (e) => keep("light", e.index),
      },
      { kind: "slider", id: "distance", text: text("distance"), min: 3, max: 30, step: 0.5, unit: " m", value: settings.distance / 10.0, onChange: (e) => keep("distance", Math.round(e.value * 10)) },
      { kind: "slider", id: "height", text: text("height"), min: 0.5, max: 15, step: 0.5, unit: " m", value: settings.height / 10.0, onChange: (e) => keep("height", Math.round(e.value * 10)) },
      { kind: "slider", id: "fov", text: text("fov"), help: text("fovHelp"), min: 10, max: 100, step: 5, unit: "°", value: settings.fov * 1.0, onChange: (e) => keep("fov", Math.round(e.value)) },
      { kind: "slider", id: "turn", text: text("turn"), help: text("turnHelp"), min: 0, max: 60, step: 2, unit: "°/s", value: settings.turn * 1.0, onChange: (e) => keep("turn", Math.round(e.value)) },
      { kind: "toggle", id: "replay", text: text("replay"), on: settings.replay == 1, onChange: (e) => keep("replay", e.on ? 1 : 0) },
      { kind: "toggle", id: "slow", text: text("slow"), on: settings.slow == 1, onChange: (e) => keep("slow", e.on ? 1 : 0) },
    ],
  });
}

export function main(): void {
  registerMenuTile({ id: "photo", title: text("name"), subtitle: text("tile"), picture: "camera" });
  on("tile_press", (press: TilePressPayload): void => {
    if (press.tileId == "photo") {
      page();
    }
  });
  on("career_ready", () => {
    for (const name of Object.keys(settings)) {
      const kept = getInt(name);
      if (kept.ok) {
        settings[name] = kept.value;
      }
    }
  });
  on("race_start", () => {
    const light = lights[settings.light];
    if (light != "own") {
      setScene(scenes[light]);
    }
  });
  on("frame", frame);
}
