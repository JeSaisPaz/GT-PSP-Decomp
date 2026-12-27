// ui.openPage: a page over the main menu; its button and its switch are the player's, and Back closes it. What is no
// page is an error, and so is a page before the menus.
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { notify, openPage } from "gtts:ui";
import type { ItemEvent, ToggleEvent } from "gtts:ui";

let done: boolean = false;

function pressed(event: ItemEvent): void {
  notify("pressed " + event.id);
}

function switched(event: ToggleEvent): void {
  notify(event.id + (event.on ? " on" : " off"));
}

function closed(): void {
  notify("closed");
}

export function main(): void {
  const early = openPage({ title: "Too early", items: [] });
  on("menu_open", (payload: MenuOpenPayload): void => {
    if (payload.menuId != "GTTopRoot" || done) {
      return;
    }
    done = true;
    const bad = openPage({ title: "Bad", items: [{ kind: "slider", min: 1.0, max: 1.0, step: 1.0, value: 1.0, onChange: closed }] });
    const page = openPage({
      title: "Live test",
      items: [
        { kind: "button", id: "go", text: "Go", onPress: pressed },
        { kind: "toggle", id: "rain", text: "Rain", on: false, onChange: switched },
      ],
      onClose: closed,
    });
    if (page.ok && !bad.ok && !early.ok) {
      notify("open, " + bad.code + ", " + early.code);
    }
  });
}
