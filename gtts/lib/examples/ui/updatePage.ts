import { openPage, updatePage } from "gtts:ui";
import type { PageFrame } from "gtts:ui";

let page: string = "";
let seconds: float = 0.0;

// The bar fills while the page is open. What the player has chosen stays.
function tick(event: PageFrame): void {
  seconds = seconds + event.deltaMs / 1000.0;
  if (seconds > 10.0) {
    seconds = 0.0;
  }
  updatePage(page, { items: [{ id: "time", value: seconds }] });
}

export function run(): GttsExampleResult {
  const opened = openPage({
    title: "Ten seconds",
    items: [
      { kind: "progress", id: "time", text: "Time", value: 0.0, max: 10.0 },
      { kind: "table", id: "drivers", head: ["Place", "Driver"], rows: [["1", "Ada"], ["2", "Grace"]] },
    ],
    onFrame: tick,
  });
  if (!opened.ok) {
    return { ok: false, code: opened.code, message: opened.message };
  }
  page = opened.value;

  const changed = updatePage(page, { subtitle: "Lap 1", items: [{ id: "drivers", marked: 1 }] });
  if (!changed.ok) {
    return { ok: false, code: changed.code, message: changed.message };
  }

  const none = updatePage("no such page", { title: "x" });
  if (none.ok || none.code !== "unknown_page") {
    return { ok: false, code: "unknown_page", message: "a page that is not open must fail" };
  }
  return { ok: true, value: null };
}
