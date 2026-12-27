import { on } from "gtts:events";
import { held } from "gtts:input";
import { notify } from "gtts:ui";

export function run(): GttsExampleResult {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && held("l") && held("r")) {
      notify("You found the secret");
    }
  });
  return { ok: true, value: null };
}
