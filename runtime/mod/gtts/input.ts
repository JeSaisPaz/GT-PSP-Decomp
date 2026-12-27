// gtts:input: what the player holds down, as the port sees it at the start of each frame.
type Any = any;

export function pressed(button: Any): boolean {
  return __var("main::pdiext::MSystemPatch::pcHost")("input.pressed", [button]);
}

export function held(button: Any): boolean {
  return __var("main::pdiext::MSystemPatch::pcHost")("input.held", [button]);
}

export function axis(name: Any): float {
  return __var("main::pdiext::MSystemPatch::pcHost")("input.axis", [name]);
}

export function key(name: Any): boolean {
  return __var("main::pdiext::MSystemPatch::pcHost")("input.key", [name]);
}

export function vibrate(strength: Any, ms: Any): Any {
  return __var("gtts:events::answer")(__var("gtts:events::host")("input.vibrate", [strength, ms]));
}
