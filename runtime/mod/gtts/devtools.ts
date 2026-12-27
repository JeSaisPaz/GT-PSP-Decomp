// gtts:devtools: what a mod's author reads in the log of the game.
type Any = any;

export function log(text: Any): void {
  __var("gtts:events::host")("core.log", [text]);
}

export function assert(condition: Any, text: Any): void {
  if (condition != true) {
    __var("gtts:events::host")("core.log", [text, "assertion failed: "]);
  }
}
