// What gtts:sound needs in the compiler's exact form: reading a name of the game that may not be there yet.
__exactLayout();
let volumes!: AdhocVal;
export {};
__module(["gtts:sound_hooks"]);
// The volume settings as the game uses them, nil while the game has not made them yet (game_start).
__rawFunctionDefine("volumes", () => {
  return __varSyms(["main", "main"], 0)["sound_runtime_parameter"];
});
__state(0);
__state(0);
