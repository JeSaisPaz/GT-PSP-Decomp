// gtts:cars inside the game's script VM, written in the compiler's exact form because it reads
// MSpecDB and the player's MCarCollection garage directly. A raw define takes one nil per
// parameter as its default.
__exactLayout();
let currentCar!: AdhocVal;
let selectCar!: AdhocVal;
let addGarageCar!: AdhocVal;
let removeGarageCar!: AdhocVal;
let carSpec!: AdhocVal;
let carPrice!: AdhocVal;
export {};
__module(["gtts:cars"]);
__rawFunctionDefine("currentCar", () => {
  let riding!: AdhocVal;
  let label!: AdhocVal;
  let name!: AdhocVal;
  riding = __var("main::GlobalStatus::checkout", 0)().user_profile.garage.getRidingCar();
  if (((((riding) as unknown) == (((null as unknown as AdhocVal)) as unknown)) as unknown as boolean)) {
    return (__var("gtts:events::success", 1) as unknown as (v: AdhocVal) => AdhocVal)(__var("gtts:events::newCarView", 2)(("" as unknown) as AdhocVal, ("" as unknown) as AdhocVal));
  }
  label = riding.getCarLabel();
  if ((((((label) as unknown) == (("" as unknown) as AdhocVal)) || (((label) as unknown) == (("no such car" as unknown) as AdhocVal))) as unknown as boolean)) {
    return (__var("gtts:events::success", 1) as unknown as (v: AdhocVal) => AdhocVal)(__var("gtts:events::newCarView", 2)(("" as unknown) as AdhocVal, ("" as unknown) as AdhocVal));
  }
  name = __var("main::gtengine::MSpecDB::getCarName", 3)(label);
  return (__var("gtts:events::success", 1) as unknown as (v: AdhocVal) => AdhocVal)(__var("gtts:events::newCarView", 2)(label, name));
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("selectCar", (carId: AdhocVal) => {
  let code!: AdhocVal;
  if ((((((carId) as unknown) == (((null as unknown as AdhocVal)) as unknown)) || (((carId) as unknown) == (("" as unknown) as AdhocVal))) as unknown as boolean)) {
    return __var("gtts:events::failure", 0)(("invalid_car_id" as unknown) as AdhocVal, ("invalid carId" as unknown) as AdhocVal);
  }
  code = __var("main::gtengine::MSpecDB::getCarCode", 1)(carId);
  if (((((code) as unknown) == ((__var("main::gtengine::MSpecDB::NO_CODE64", 2)) as unknown)) as unknown as boolean)) {
    return __var("gtts:events::failure", 0)(("unknown_car" as unknown) as AdhocVal, ((("unknown car: " as unknown) as number) + (carId as unknown as number)) as unknown as AdhocVal);
  }
  __var("main::GlobalStatus::checkout", 3)().user_profile.garage.rideCar(code, (0 as int));
  __var("gtts:ui::trace", 4)(((("car select " as unknown) as number) + (carId as unknown as number)) as unknown as AdhocVal);
  return (__var("gtts:events::success", 5) as unknown as (v: AdhocVal) => AdhocVal)(null as unknown as AdhocVal);
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("addGarageCar", (carId: AdhocVal) => {
  let code!: AdhocVal;
  let garage!: AdhocVal;
  if ((((((carId) as unknown) == (((null as unknown as AdhocVal)) as unknown)) || (((carId) as unknown) == (("" as unknown) as AdhocVal))) as unknown as boolean)) {
    return __var("gtts:events::failure", 0)(("invalid_car_id" as unknown) as AdhocVal, ("invalid carId" as unknown) as AdhocVal);
  }
  code = __var("main::gtengine::MSpecDB::getCarCode", 1)(carId);
  if (((((code) as unknown) == ((__var("main::gtengine::MSpecDB::NO_CODE64", 2)) as unknown)) as unknown as boolean)) {
    return __var("gtts:events::failure", 0)(("unknown_car" as unknown) as AdhocVal, ((("unknown car: " as unknown) as number) + (carId as unknown as number)) as unknown as AdhocVal);
  }
  garage = __var("main::GlobalStatus::checkout", 3)().user_profile.garage;
  if (((garage.hasCar(code)) as unknown as boolean)) {
    return __var("gtts:events::failure", 0)(("car_already_in_garage" as unknown) as AdhocVal, ((("car already in garage: " as unknown) as number) + (carId as unknown as number)) as unknown as AdhocVal);
  }
  garage.addCar(code, (0 as int));
  __var("gtts:ui::trace", 4)(((("car add " as unknown) as number) + (carId as unknown as number)) as unknown as AdhocVal);
  return (__var("gtts:events::success", 5) as unknown as (v: AdhocVal) => AdhocVal)(null as unknown as AdhocVal);
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("removeGarageCar", (carId: AdhocVal) => {
  let code!: AdhocVal;
  let garage!: AdhocVal;
  if ((((((carId) as unknown) == (((null as unknown as AdhocVal)) as unknown)) || (((carId) as unknown) == (("" as unknown) as AdhocVal))) as unknown as boolean)) {
    return __var("gtts:events::failure", 0)(("invalid_car_id" as unknown) as AdhocVal, ("invalid carId" as unknown) as AdhocVal);
  }
  code = __var("main::gtengine::MSpecDB::getCarCode", 1)(carId);
  if (((((code) as unknown) == ((__var("main::gtengine::MSpecDB::NO_CODE64", 2)) as unknown)) as unknown as boolean)) {
    return __var("gtts:events::failure", 0)(("car_not_in_garage" as unknown) as AdhocVal, ((("car not in garage: " as unknown) as number) + (carId as unknown as number)) as unknown as AdhocVal);
  }
  garage = __var("main::GlobalStatus::checkout", 3)().user_profile.garage;
  if (!((garage.hasCar(code)) as unknown as boolean)) {
    return __var("gtts:events::failure", 0)(("car_not_in_garage" as unknown) as AdhocVal, ((("car not in garage: " as unknown) as number) + (carId as unknown as number)) as unknown as AdhocVal);
  }
  garage.removeCar(code, (0 as int));
  __var("gtts:ui::trace", 4)(((("car remove " as unknown) as number) + (carId as unknown as number)) as unknown as AdhocVal);
  return (__var("gtts:events::success", 5) as unknown as (v: AdhocVal) => AdhocVal)(null as unknown as AdhocVal);
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("carSpec", (carId: AdhocVal) => {
  let code!: AdhocVal;
  let spec!: AdhocVal;
  let raw!: AdhocVal;
  if ((((((carId) as unknown) == (((null as unknown as AdhocVal)) as unknown)) || (((carId) as unknown) == (("" as unknown) as AdhocVal))) as unknown as boolean)) {
    return __var("gtts:events::failure", 0)(("invalid_car_id" as unknown) as AdhocVal, ("invalid carId" as unknown) as AdhocVal);
  }
  code = __var("main::gtengine::MSpecDB::getCarCode", 1)(carId);
  if (((((code) as unknown) == ((__var("main::gtengine::MSpecDB::NO_CODE64", 2)) as unknown)) as unknown as boolean)) {
    return __var("gtts:events::failure", 0)(("unknown_car" as unknown) as AdhocVal, ((("unknown car: " as unknown) as number) + (carId as unknown as number)) as unknown as AdhocVal);
  }
  spec = __var("gtts:events::newCarSpec", 3)(carId, __var("main::gtengine::MSpecDB::getCarName", 4)(code));
  spec.price = __var("main::gtengine::MSpecDB::getCarPrice", 5)(code);
  spec.sellPrice = __var("main::gtengine::MSpecDB::getCarSellPrice", 6)(code);
  spec.year = __var("main::gtengine::MSpecDB::getCarYear", 7)(code);
  spec.countryCode = __var("main::gtengine::MSpecDB::getCarCountry", 8)(code);
  spec.makerLabel = __var("main::gtengine::MSpecDB::getMakerLabel", 9)(code);
  spec.tunerLabel = __var("main::gtengine::MSpecDB::getTunerLabel", 10)(code);
  spec.category = __var("main::gtengine::MSpecDB::getCarCategory", 11)(code);
  spec.drivetrain = __var("gtts:events::cleanCatalogText", 12)(__var("main::gtengine::MSpecDB::getCarDriveTrain", 13)(code));
  spec.torque = __var("gtts:events::cleanCatalogText", 12)(__var("main::gtengine::MSpecDB::getCarCatalogTQ", 14)(code, (0 as int)));
  spec.displacement = __var("gtts:events::cleanCatalogText", 12)(__var("main::gtengine::MSpecDB::getCarCatalogDisplacement", 15)(code, (0 as int)));
  raw = __var("gtts:events::cleanCatalogText", 12)(__var("main::gtengine::MSpecDB::getCarCatalogPS", 16)(code, (0 as int)));
  if (((((raw) as unknown) != (("" as unknown) as AdhocVal)) as unknown as boolean)) {
    spec.powerPs = raw.toInt();
  }
  raw = __var("gtts:events::cleanCatalogText", 12)(__var("main::gtengine::MSpecDB::getCarCatalogMs", 17)(code, (0 as int)));
  if (((((raw) as unknown) != (("" as unknown) as AdhocVal)) as unknown as boolean)) {
    spec.massKg = raw.toInt();
  }
  raw = __var("gtts:events::cleanCatalogText", 12)(__var("main::gtengine::MSpecDB::getCarCatalogLength", 18)(code, (0 as int)));
  if (((((raw) as unknown) != (("" as unknown) as AdhocVal)) as unknown as boolean)) {
    spec.lengthMm = raw.toInt();
  }
  raw = __var("gtts:events::cleanCatalogText", 12)(__var("main::gtengine::MSpecDB::getCarCatalogWidth", 19)(code, (0 as int)));
  if (((((raw) as unknown) != (("" as unknown) as AdhocVal)) as unknown as boolean)) {
    spec.widthMm = raw.toInt();
  }
  raw = __var("gtts:events::cleanCatalogText", 12)(__var("main::gtengine::MSpecDB::getCarCatalogHeight", 20)(code, (0 as int)));
  if (((((raw) as unknown) != (("" as unknown) as AdhocVal)) as unknown as boolean)) {
    spec.heightMm = raw.toInt();
  }
  return (__var("gtts:events::success", 21) as unknown as (v: AdhocVal) => AdhocVal)(spec);
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("carPrice", (carId: AdhocVal) => {
  let code!: AdhocVal;
  if ((((((carId) as unknown) == (((null as unknown as AdhocVal)) as unknown)) || (((carId) as unknown) == (("" as unknown) as AdhocVal))) as unknown as boolean)) {
    return __var("gtts:events::failure", 0)(("invalid_car_id" as unknown) as AdhocVal, ("invalid carId" as unknown) as AdhocVal);
  }
  code = __var("main::gtengine::MSpecDB::getCarCode", 1)(carId);
  if (((((code) as unknown) == ((__var("main::gtengine::MSpecDB::NO_CODE64", 2)) as unknown)) as unknown as boolean)) {
    return __var("gtts:events::failure", 0)(("unknown_car" as unknown) as AdhocVal, ((("unknown car: " as unknown) as number) + (carId as unknown as number)) as unknown as AdhocVal);
  }
  return (__var("gtts:events::success", 3) as unknown as (v: AdhocVal) => AdhocVal)(__var("main::gtengine::MSpecDB::getCarPrice", 4)(code));
});
__state(0);
__state(0);
