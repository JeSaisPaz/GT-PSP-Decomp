import { language, notify } from "gtts:ui";

export function run(): GttsExampleResult {
  const now: string = language();
  if (now == "fr") {
    notify("Bonjour !");
  } else {
    notify("Hello!");
  }
  return { ok: true, value: null };
}
