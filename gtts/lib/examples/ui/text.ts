import { notify, text } from "gtts:ui";

// The mod has texts/en.json {"hello": "Welcome to {1}!"} and texts/fr.json {"hello": "Bienvenue dans {1} !"}.
export function run(): GttsExampleResult {
  notify(text("hello", ["Traffic"]));
  if (text("no.such.key") != "no.such.key") {
    return { ok: false, code: "unknown_key", message: "a key without a text must stand for itself" };
  }
  return { ok: true, value: null };
}
