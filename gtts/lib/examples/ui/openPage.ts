import { notify, openPage } from "gtts:ui";
import type { ChoiceEvent, ItemEvent, SliderEvent, ToggleEvent } from "gtts:ui";

let level: int = 1;
let traffic: float = 40.0;
let rain: boolean = false;

function levelChosen(event: ChoiceEvent): void {
  level = event.index;
}

function trafficSet(event: SliderEvent): void {
  traffic = event.value;
}

function rainSwitched(event: ToggleEvent): void {
  rain = event.on;
}

function start(event: ItemEvent): void {
  notify("Pressed " + event.id);
}

// Call this from a handler of menu_open or tile_press.
export function run(): GttsExampleResult {
  const opened = openPage({
    title: "Traffic",
    items: [
      { kind: "choice", id: "level", text: "Difficulty", options: ["Easy", "Normal", "Hard"], index: level, onChange: levelChosen },
      { kind: "slider", id: "traffic", text: "Cars on the road", min: 0.0, max: 100.0, step: 5.0, value: traffic, unit: " %", onChange: trafficSet },
      { kind: "toggle", id: "rain", text: "Rain", help: "The road is slippery then", on: rain, onChange: rainSwitched },
      { kind: "gap" },
      { kind: "button", id: "start", text: "Start", onPress: start },
    ],
  });
  if (!opened.ok) {
    return { ok: false, code: opened.code, message: opened.message };
  }

  const broken = openPage({ title: "Broken", items: [{ kind: "choice", text: "Tyres", options: ["Soft"], index: 1, onChange: levelChosen }] });
  if (broken.ok || broken.code !== "invalid_page") {
    return { ok: false, code: "invalid_page", message: "an index past the options must fail" };
  }
  return { ok: true, value: null };
}
