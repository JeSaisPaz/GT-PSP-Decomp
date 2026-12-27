// A page whose onClose opens a page again: when the game goes into a race, all are closed and none opens, or the game
// would hang there.
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { launchRace } from "gtts:gameplay";
import { notify, openPage } from "gtts:ui";

let done: boolean = false;
let opened: int = 0;

function show(): void {
  opened = opened + 1;
  const page = openPage({ title: "Again", items: [], onClose: () => { show(); } });
  notify("page " + opened + (page.ok ? " open" : " " + page.code));
}

export function main(): void {
  on("menu_open", (payload: MenuOpenPayload): void => {
    if (payload.menuId == "GTTopRoot" && !done) {
      done = true;
      show();
      launchRace({ courseId: "autumn_ps2", laps: 1, opponents: [], playerCarId: "ac_427_sc_66" });
    }
  });
}
