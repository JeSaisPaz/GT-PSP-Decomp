// The whole library and the parts of the game, for a game without mods: the host runs this in the game's root module when
// the player turns the page on the main menu for the first time (runtime/mod/menu_pages.hpp). Until then nothing of ours is
// in the game, so that it does, reads and holds nothing for what nobody has asked for. The key goes on to key() of tiles.ts.
__exactLayout();
let s0!: AdhocVal;
let s1!: AdhocVal;
let s2!: AdhocVal;
let s3!: AdhocVal;
export {};
__varSyms(["main", "main"], 0).load("/scripts/gtmod/loader");
__var("main::gtts:tiles::adopt", 1)(__var("__projects__::ArcadeProject::GTTopRoot", 2));
__state(0);
