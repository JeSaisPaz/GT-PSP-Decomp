// What runtime/mod/script_mods.cpp knows of the mods it loaded: it puts its own texts in the place of
// these two (built with `--module gtts:mods`).

// For each script slot the first slot of its mod, a digit each.
export function firstSlots(): string {
  return "@FIRST_SLOTS@";
}

// The pictures of all mods, " <first slot>/<name> <first slot>/<name> ... ".
export function pictures(): string {
  return "@PICTURES@";
}
