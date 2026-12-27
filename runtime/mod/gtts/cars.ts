// gtts:cars inside the game's script VM, written in the compiler's exact form because it reads
// MSpecDB and the player's MCarCollection garage directly. A raw define takes one nil per
// parameter as its default.
__exactLayout();
let wellFormed!: AdhocVal;
let find!: AdhocVal;
let amount!: AdhocVal;
let garage!: AdhocVal;
let currentCar!: AdhocVal;
let selectCar!: AdhocVal;
let addGarageCar!: AdhocVal;
let removeGarageCar!: AdhocVal;
let carSpec!: AdhocVal;
let carPrice!: AdhocVal;
export {};
__module(["gtts:cars"]);
// Whether `carId` is 1 to 64 of the characters a car id may hold.
__pushStmt(null);
__rawFunctionDefine("wellFormed", (carId: AdhocVal) => {
  let letters!: AdhocVal;
  let letter!: AdhocVal;
  let i!: int;
  letters = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_.-";
  i = 0 as int;
  while (i <= (64 as int)) {
    letter = carId.substr(i, 1 as int);
    if (letter == "") {
      return i > (0 as int);
    }
    // The game's rfind searches from the front.
    if (letters.rfind(letter) == (-1 as int)) {
      return false;
    }
    i = i + (1 as int);
  }
  return false;
});
// The game's code of the car `carId`, or the error to answer. The natives fault on a value that is
// not a text, so nothing else may reach them.
__pushStmt(null);
__rawFunctionDefine("find", (carId: AdhocVal) => {
  let code!: AdhocVal;
  if (carId == null || !carId.isInstanceOf(__var("System::String", 0))) {
    return __var("gtts:events::failure", 1)("invalid_car_id", "invalid carId");
  }
  code = __var("main::gtengine::MSpecDB::getCarCode", 2)(carId);
  if (code != __var("main::gtengine::MSpecDB::NO_CODE64", 3)) {
    return __var("gtts:events::success", 4)(code);
  }
  if (!__var("gtts:cars::wellFormed", 5)(carId)) {
    return __var("gtts:events::failure", 1)("invalid_car_id", "invalid carId: " + carId);
  }
  return __var("gtts:events::failure", 1)("unknown_car", "unknown car: " + carId);
});
// A catalogue number, 0 where the game shows none.
__pushStmt(null);
__rawFunctionDefine("amount", (text: AdhocVal) => {
  let clean!: AdhocVal;
  clean = __var("gtts:events::catalogText", 0)(text);
  if (clean == "") {
    return 0 as int;
  }
  return clean.toInt();
});
// The player's garage, nil while the game has no profile yet (game_start).
__rawFunctionDefine("garage", () => {
  let player!: AdhocVal;
  player = __var("gtts:career::profile", 0)();
  if (player == null) {
    return null;
  }
  return player.garage;
});
__rawFunctionDefine("currentCar", () => {
  let cars!: AdhocVal;
  let label!: AdhocVal;
  cars = __var("gtts:cars::garage", 0)();
  if (cars == null) {
    return __var("gtts:events::unavailable", 1)();
  }
  label = cars.getRidingCar().getCarLabel();
  if (label == "" || label == "no such car") {
    return __var("gtts:events::success", 2)(__var("gtts:events::newCarView", 3)("", ""));
  }
  return __var("gtts:events::success", 2)(__var("gtts:events::newCarView", 3)(label, __var("main::gtengine::MSpecDB::getCarName", 4)(label)));
});
// The garage counts a car per colour. The car being driven keeps its colour; of another car the
// first colour owned is taken. The race takes its car from the game context, not from the garage, and
// opening Single Player takes it from the arcade car, the player's last choice there.
__pushStmt(null);
__rawFunctionDefine("selectCar", (carId: AdhocVal) => {
  let found!: AdhocVal;
  let cars!: AdhocVal;
  let riding!: AdhocVal;
  let chosen!: AdhocVal;
  let colour!: int;
  found = __var("gtts:cars::find", 0)(carId);
  if (!found.ok) {
    return found;
  }
  cars = __var("gtts:cars::garage", 1)();
  if (cars == null) {
    return __var("gtts:events::unavailable", 2)();
  }
  riding = cars.getRidingCar();
  chosen = false;
  if (riding.getCarLabel() == carId) {
    chosen = cars.rideCar(riding);
  }
  colour = 0 as int;
  while (!chosen && colour < (__var("main::gtengine::MSpecDB::getCarVariation", 3)(found.value) as number)) {
    chosen = cars.rideCar(found.value, colour);
    colour = colour + (1 as int);
  }
  if (!chosen) {
    return __var("gtts:events::failure", 4)("car_not_in_garage", "car not in garage: " + carId);
  }
  __var("main::GlobalStatus::game_context", 5).setCar(cars.getRidingCar());
  __var("main::GlobalStatus::game_context", 5).setArcadeCar(cars.getRidingCar());
  __var("gtts:ui::trace", 6)("car select " + carId);
  return __var("gtts:events::success", 7)(null as unknown as AdhocVal);
});
__pushStmt(null);
__rawFunctionDefine("addGarageCar", (carId: AdhocVal) => {
  let found!: AdhocVal;
  let cars!: AdhocVal;
  found = __var("gtts:cars::find", 0)(carId);
  if (!found.ok) {
    return found;
  }
  cars = __var("gtts:cars::garage", 1)();
  if (cars == null) {
    return __var("gtts:events::unavailable", 2)();
  }
  if (cars.hasCar(found.value)) {
    return __var("gtts:events::failure", 3)("car_already_in_garage", "car already in garage: " + carId);
  }
  cars.addCar(found.value, 0 as int);
  __var("gtts:ui::trace", 4)("car add " + carId);
  return __var("gtts:events::success", 5)(null as unknown as AdhocVal);
});
// Takes one car away, in the first colour owned.
__pushStmt(null);
__rawFunctionDefine("removeGarageCar", (carId: AdhocVal) => {
  let found!: AdhocVal;
  let cars!: AdhocVal;
  let gone!: AdhocVal;
  let colour!: int;
  found = __var("gtts:cars::find", 0)(carId);
  if (!found.ok && found.code == "invalid_car_id") {
    return found;
  }
  cars = __var("gtts:cars::garage", 1)();
  if (cars == null) {
    return __var("gtts:events::unavailable", 2)();
  }
  gone = false;
  if (found.ok) {
    colour = 0 as int;
    while (!gone && colour < (__var("main::gtengine::MSpecDB::getCarVariation", 3)(found.value) as number)) {
      gone = cars.removeCar(found.value, colour);
      colour = colour + (1 as int);
    }
  }
  if (!gone) {
    return __var("gtts:events::failure", 4)("car_not_in_garage", "car not in garage: " + carId);
  }
  // The garage would go on naming a car being driven that is no longer in it.
  if (!cars.rideCar(cars.getRidingCar())) {
    cars.rideCar(__var("main::gtengine::MSpecDB::NO_CODE64", 5), 0 as int);
  }
  __var("gtts:ui::trace", 6)("car remove " + carId);
  return __var("gtts:events::success", 7)(null as unknown as AdhocVal);
});
__pushStmt(null);
__rawFunctionDefine("carSpec", (carId: AdhocVal) => {
  let found!: AdhocVal;
  let code!: AdhocVal;
  let spec!: AdhocVal;
  let power!: AdhocVal;
  let torque!: AdhocVal;
  found = __var("gtts:cars::find", 0)(carId);
  if (!found.ok) {
    return found;
  }
  code = found.value;
  spec = __var("gtts:events::newCarSpec", 1)(carId, __var("main::gtengine::MSpecDB::getCarName", 2)(code));
  spec.price = __var("main::gtengine::MSpecDB::getCarPrice", 3)(code);
  spec.sellPrice = __var("main::gtengine::MSpecDB::getCarSellPrice", 4)(code);
  spec.year = __var("main::gtengine::MSpecDB::getCarYear", 5)(code);
  spec.countryCode = __var("main::gtengine::MSpecDB::getCarCountry", 6)(code);
  spec.makerLabel = __var("main::gtengine::MSpecDB::getMakerLabel", 7)(code);
  spec.tunerLabel = __var("main::gtengine::MSpecDB::getTunerLabel", 8)(code);
  spec.category = __var("main::gtengine::MSpecDB::getCarCategory", 9)(code);
  spec.drivetrain = __var("gtts:events::catalogText", 10)(__var("main::gtengine::MSpecDB::getCarDriveTrain", 11)(code));
  spec.displacement = __var("gtts:events::catalogText", 10)(__var("main::gtengine::MSpecDB::getCarCatalogDisplacement", 12)(code, 0 as int));
  spec.massKg = __var("gtts:cars::amount", 13)(__var("main::gtengine::MSpecDB::getCarCatalogMs", 14)(code, 0 as int));
  spec.lengthMm = __var("gtts:cars::amount", 13)(__var("main::gtengine::MSpecDB::getCarCatalogLength", 15)(code, 0 as int));
  spec.widthMm = __var("gtts:cars::amount", 13)(__var("main::gtengine::MSpecDB::getCarCatalogWidth", 16)(code, 0 as int));
  spec.heightMm = __var("gtts:cars::amount", 13)(__var("main::gtengine::MSpecDB::getCarCatalogHeight", 17)(code, 0 as int));
  // The catalogue gives power and torque in the units the player chose: read them in PS and kgfm
  // (unit 0) and put the player's back, with nothing in between that can leave the function.
  power = __var("main::pdiext::MUnit::GetCurrentUnitOfPower", 18)();
  torque = __var("main::pdiext::MUnit::GetCurrentUnitOfTorque", 19)();
  __var("main::pdiext::MUnit::SetUnitOfPower", 20)(0 as int);
  __var("main::pdiext::MUnit::SetUnitOfTorque", 21)(0 as int);
  spec.powerPs = __var("main::gtengine::MSpecDB::getCarCatalogPs", 22)(code, 0 as int);
  spec.torque = __var("main::gtengine::MSpecDB::getCarCatalogTq", 23)(code, 0 as int);
  __var("main::pdiext::MUnit::SetUnitOfPower", 20)(power);
  __var("main::pdiext::MUnit::SetUnitOfTorque", 21)(torque);
  spec.powerPs = __var("gtts:cars::amount", 13)(spec.powerPs);
  spec.torque = __var("gtts:events::catalogText", 10)(spec.torque);
  return __var("gtts:events::success", 24)(spec);
});
__pushStmt(null);
__rawFunctionDefine("carPrice", (carId: AdhocVal) => {
  let found!: AdhocVal;
  found = __var("gtts:cars::find", 0)(carId);
  if (!found.ok) {
    return found;
  }
  return __var("gtts:events::success", 1)(__var("main::gtengine::MSpecDB::getCarPrice", 2)(found.value));
});
__state(0);
__state(0);
