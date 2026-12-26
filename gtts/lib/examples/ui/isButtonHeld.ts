import { isButtonHeld } from "gtts:ui";
import type { PadButton } from "gtts:ui";

export function run(): GttsExampleResult {
  const held = isButtonHeld("r");
  if (!held.ok) {
    return { ok: false, code: held.code, message: "isButtonHeld failed" };
  }
  const badButton = ("tur" + "bo") as PadButton;
  const bad = isButtonHeld(badButton);
  if (!bad.ok) {
    if (bad.code !== "unknown_button") {
      return { ok: false, code: bad.code, message: "expected unknown_button" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_button", message: "unknown button name must fail" };
}
