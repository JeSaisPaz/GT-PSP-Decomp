// ui.closePage: with onBack a page stays until its mod closes it, once.
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { closePage, notify, openPage } from "gtts:ui";

let done: boolean = false;

function pressed(): void {}

function closed(): void {
  notify("closed");
}

function back(): void {
  notify("back");
  const first = closePage();
  const second = closePage();
  if (first.ok && !second.ok) {
    notify("then " + second.code);
  }
}

export function main(): void {
  on("menu_open", (payload: MenuOpenPayload): void => {
    if (payload.menuId == "GTTopRoot" && !done) {
      done = true;
      openPage({ title: "Live test", items: [{ kind: "button", text: "Nothing", onPress: pressed }], onBack: back, onClose: closed });
    }
  });
}
