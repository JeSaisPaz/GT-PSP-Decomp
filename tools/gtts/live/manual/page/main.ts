import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { ask, closePage, language, notify, openPage, registerMenuTile, text, updatePage } from "gtts:ui";

let driver: string = "Ada";
let wing: float = 5.0;

export function main(): void {
  registerMenuTile({ id: "pit", title: "Pit wall", picture: "flag" });

  on("tile_press", () => {
    const opened = openPage({
      title: text("title"),
      help: `Language: ${language()}`,
      items: [
        {
          kind: "button", id: "box", text: "Box, box", onPress: () => {
            ask({
              text: text("sure", [driver]),
              buttons: ["Yes", "No"],
              onAnswer: (answer) => {
                if (answer.button == 0) {
                  log(text("called", [driver]));
                  updatePage(page, { items: [{ id: "box", disabled: true, value: "called" }] });
                }
              },
            });
          },
        },
        { kind: "toggle", id: "rain", text: "Rain tyres ready", on: false, onChange: (event) => log(`rain tyres ${event.on}`) },
        { kind: "choice", id: "plan", text: "Plan", options: ["A", "B"], index: 0, onChange: (event) => log(`plan ${event.index}`) },
        { kind: "slider", id: "wing", text: "Front wing", min: 0.0, max: 10.0, step: 1.0, value: wing, onChange: (event) => { wing = event.value; } },
        { kind: "input", id: "driver", text: text("driver"), value: driver, maxLength: 12, onChange: (event) => { driver = event.value; } },
        { kind: "gap" },
        { kind: "table", head: ["Lap", "Time"], rows: [["1", "1'24.102"], ["2", "1'23.456"]], marked: 1 },
        { kind: "button", text: "Done", onPress: () => closePage() },
      ],
      onClose: () => notify("The pit wall is closed."),
    });
    const page = opened.ok ? opened.value : "";
  });
}
