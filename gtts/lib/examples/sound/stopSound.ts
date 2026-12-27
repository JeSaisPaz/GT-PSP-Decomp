import { playSound, stopSound } from "gtts:sound";

export function run(): GttsExampleResult {
  const horn = playSound("sounds/horn.ogg");
  if (horn.ok) stopSound(horn.value);
  return { ok: true, value: null };
}
