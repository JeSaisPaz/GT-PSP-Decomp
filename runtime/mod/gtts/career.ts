// gtts:career inside the game's script VM, written in the compiler's exact form because it reads
// and writes the game's own status. A raw define takes one nil per parameter as its default.
__exactLayout();
let credits!: AdhocVal;
let addCredits!: AdhocVal;
let day!: AdhocVal;
let addCar!: AdhocVal;
export {};
__module(["gtts:career"]);
__rawFunctionDefine("credits", () => {
  return (__var("gtts:events::success", 0) as unknown as (v: AdhocVal) => AdhocVal)(__var("main::GlobalStatus::checkout", 1)().user_profile.cash);
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("addCredits", (delta: AdhocVal) => {
  let profile!: AdhocVal;
  profile = __var("main::GlobalStatus::checkout", 0)().user_profile;
  profile.cash = ((profile.cash as unknown as number) + (delta as unknown as number)) as unknown as AdhocVal;
  __var("gtts:events::paid", 3)(delta);
  __var("gtts:ui::trace", 2)(((("credits add " as unknown) as number) + (delta as unknown as number)) as unknown as AdhocVal);
  return (__var("gtts:events::success", 1) as unknown as (v: AdhocVal) => AdhocVal)(profile.cash);
});
__rawFunctionDefine("day", () => {
  return (__var("gtts:events::success", 0) as unknown as (v: AdhocVal) => AdhocVal)(((__var("main::GlobalStatus::checkout", 1)().user_profile.calendar.getGameDay() as unknown as number) + ((1 as int) as unknown as number)) as unknown as AdhocVal);
});
// Puts the car with spec database label `label` in the garage, in its first colour.
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("addCar", (label: AdhocVal) => {
  __var("main::GlobalStatus::checkout", 0)().user_profile.garage.addCar(__var("main::gtengine::MSpecDB::getCarCode", 1)(label), (0 as int));
  __var("gtts:ui::trace", 3)(((("car add " as unknown) as number) + (label as unknown as number)) as unknown as AdhocVal);
  return (__var("gtts:events::success", 2) as unknown as (v: AdhocVal) => AdhocVal)((0 as int) as unknown as AdhocVal);
});
__state(0);
__state(0);
