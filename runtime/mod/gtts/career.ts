// gtts:career inside the game's script VM, written in the compiler's exact form because it reads
// and writes the game's own status. A raw define takes one nil per parameter as its default.
__exactLayout();
let profile!: AdhocVal;
let credits!: AdhocVal;
let addCredits!: AdhocVal;
let day!: AdhocVal;
let addCar!: AdhocVal;
export {};
__module(["gtts:career"]);
// The player's profile, nil while the game has none yet (game_start).
__rawFunctionDefine("profile", () => {
  let status!: AdhocVal;
  status = __var("main::GlobalStatus::checkout", 0)();
  if (status == null) {
    return null;
  }
  return status.user_profile;
});
__rawFunctionDefine("credits", () => {
  let player!: AdhocVal;
  player = __var("gtts:career::profile", 0)();
  if (player == null) {
    return __var("gtts:events::unavailable", 1)();
  }
  return __var("gtts:events::success", 2)(player.cash);
});
__pushStmt(null);
__rawFunctionDefine("addCredits", (delta: AdhocVal) => {
  let player!: AdhocVal;
  let cash!: AdhocVal;
  player = __var("gtts:career::profile", 0)();
  if (player == null) {
    return __var("gtts:events::unavailable", 1)();
  }
  // Anything else would be stored as the balance: a text turns it into a text.
  if (delta == null || !(delta.isInstanceOf(__var("System::Int", 5)) || delta.isInstanceOf(__var("System::Long", 6)))) {
    return __var("gtts:events::failure", 7)("invalid_credits", "addCredits takes a whole number");
  }
  cash = (player.cash as number) + (delta as number);
  if ((cash as number) < (0 as int) || (cash as number) > (999999999 as int)) {
    return __var("gtts:events::failure", 7)("invalid_credits", "the balance must stay within 0 to 999999999");
  }
  player.cash = cash;
  __var("gtts:events::paid", 2)(delta);
  __var("gtts:ui::trace", 3)("credits add " + delta);
  return __var("gtts:events::success", 4)(player.cash);
});
__rawFunctionDefine("day", () => {
  let player!: AdhocVal;
  player = __var("gtts:career::profile", 0)();
  if (player == null) {
    return __var("gtts:events::unavailable", 1)();
  }
  return __var("gtts:events::success", 2)((player.calendar.getGameDay() as number) + (1 as int));
});
// Puts the car with spec database label `label` in the garage, in its first colour.
__pushStmt(null);
__rawFunctionDefine("addCar", (label: AdhocVal) => {
  let player!: AdhocVal;
  let found!: AdhocVal;
  player = __var("gtts:career::profile", 0)();
  if (player == null) {
    return __var("gtts:events::unavailable", 1)();
  }
  found = __var("gtts:cars::find", 2)(label);
  if (!found.ok) {
    return found;
  }
  player.garage.addCar(found.value, 0 as int);
  __var("gtts:ui::trace", 3)("car add " + label);
  return __var("gtts:events::success", 4)(0 as int);
});
__state(0);
__state(0);
