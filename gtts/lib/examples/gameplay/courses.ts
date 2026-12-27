import { courses } from "gtts:gameplay";

// Counts the courses on dirt.
export function run(): GttsExampleResult {
  const all = courses();
  if (!all.ok) {
    // "unavailable": the game is still starting.
    return { ok: false, code: all.code, message: all.message };
  }
  let dirt: int = 0;
  let i: int = 0;
  while (i < all.value.length) {
    if (all.value[i].surface == "dirt") {
      dirt = dirt + 1;
    }
    i = i + 1;
  }
  if (dirt == 0) {
    return { ok: false, code: "assertion_failed", message: "the game has dirt courses" };
  }
  return { ok: true, value: null };
}
