// What the parts of the game have besides the gtts library: a value of the game's scripts or of the library's own, by its
// name. `__var("gtts:events::host")("music.list", [])` calls a host function (runtime/mod/api/gtts_host.hpp).
// deno-lint-ignore no-explicit-any
declare function __var(name: string): any;
