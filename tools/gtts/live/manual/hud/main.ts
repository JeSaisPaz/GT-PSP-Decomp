import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { car } from "gtts:gameplay";
import { hide, message, resetParts, setPart, show } from "gtts:hud";

let paused: boolean = false;

export function main(): void {
  on("race_grid", () => {
    resetParts();
    const moved = setPart("map", { visible: false });
    log(moved.ok ? "map hidden" : moved.message);
  });

  on("race_go", () => {
    const said = message("Push!", 3.0);
    log(said.ok ? "push" : said.code);
  });

  on("race_pause", (event) => {
    paused = event.paused;
    if (paused) {
      hide("speed");
    }
  });

  on("frame", (event) => {
    const me = car(0);
    if (event.place == "menu" || paused || !me.ok) {
      return;
    }
    show("speed", [
      { shape: "rect", x: 8, y: 180, width: 92, height: 22, colour: "#000000a0" },
      { shape: "text", x: 94, y: 182, text: `${Math.round(me.value.speedKmh)} km/h`, size: 16, colour: "#ffcc00", align: "right" },
    ]);
  });
}
