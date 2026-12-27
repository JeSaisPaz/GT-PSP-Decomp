import { day } from "gtts:career";
import { on } from "gtts:events";
import { getInt, setInt } from "gtts:save";
import { notify, openPage } from "gtts:ui";

let greets: boolean = true;

export function main(): void {
  on("career_ready", () => {
    const kept = getInt("greets");
    greets = !kept.ok || kept.value == 1;
  });
  on("menu_open", (event) => {
    const today = day();
    if (event.menuId == "GTTopRoot" && greets && today.ok) {
      notify(`Good morning, it is day ${today.value}`);
    }
  });
  // The player pressed Settings of this mod on the page Mods.
  on("settings_open", () => {
    openPage({
      title: "Morning greeting",
      items: [
        { kind: "toggle", text: "Greet me in the main menu", on: greets, onChange: (event) => {
          greets = event.on;
          setInt("greets", greets ? 1 : 0);
          notify(greets ? "I will greet you" : "I will be quiet");
        } },
      ],
    });
  });
}
