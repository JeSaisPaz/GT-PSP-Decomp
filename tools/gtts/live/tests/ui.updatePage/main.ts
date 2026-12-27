// ui.updatePage: the change of a button's text, and of what a press does, while the player's place on the page stays.
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { notify, openPage, updatePage } from "gtts:ui";
import type { ItemEvent, RowEvent } from "gtts:ui";

let done: boolean = false;
let page: string = "";

function row(event: RowEvent): void {
  const kept = updatePage(page, { items: [{ id: "table", marked: event.row }] });
  notify("row " + event.row + (kept.ok ? "" : " " + kept.code));
}

function pressed(event: ItemEvent): void {
  const changed = updatePage(page, { subtitle: "Changed", items: [{ id: "table", rows: [["1"], ["2"]], onPress: row }] });
  const wrong = updatePage(page, { items: [{ id: "table", marked: -5 }] });
  const none = updatePage("page999", { title: "x" });
  if (changed.ok && !wrong.ok && !none.ok) {
    notify("changed, " + wrong.code + ", " + none.code);
  }
}

export function main(): void {
  on("menu_open", (payload: MenuOpenPayload): void => {
    if (payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const opened = openPage({ title: "Live test", items: [{ kind: "button", text: "Go", onPress: pressed }, { kind: "table", id: "table", rows: [] }] });
      if (opened.ok) {
        page = opened.value;
      }
    }
  });
}
