import { message } from "gtts:hud";

export function run(): GttsExampleResult {
  const said = message("Last lap", 4.0);
  if (!said.ok) {
    return { ok: false, code: said.code, message: said.message };
  }
  const wrong = message("");
  if (wrong.ok || wrong.code != "invalid_text") {
    return { ok: false, code: "assertion_failed", message: "an empty message says nothing" };
  }
  return { ok: true, value: null };
}
