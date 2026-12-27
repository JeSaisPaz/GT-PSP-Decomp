import { resetParts, setPart } from "gtts:hud";

export function run(): GttsExampleResult {
  const hidden = setPart("all", { visible: false });
  if (!hidden.ok) {
    return { ok: false, code: hidden.code, message: hidden.message };
  }
  const back = resetParts();
  if (!back.ok) {
    return { ok: false, code: back.code, message: back.message };
  }
  return { ok: true, value: null };
}
