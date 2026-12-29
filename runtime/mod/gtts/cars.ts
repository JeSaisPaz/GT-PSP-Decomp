// gtts:cars inside the game's script VM (built with `--module gtts:cars`): car records, the player's garage, dealers
// and car settings. What a mod gives is looked at before the game sees it: a comparison or a native with a value of
// the wrong kind ends the mod here, in our line.

type Any = any;

function fail(code: string, words: string): Any {
  return __var("gtts:events::failure")(code, words);
}

function good(value: Any): Any {
  return __var("gtts:events::success")(value);
}

function isText(value: Any): Any {
  return __var("gtts:events::isText")(value);
}

function isInt(value: Any): Any {
  return __var("gtts:events::isInt")(value);
}

function isNumber(value: Any): Any {
  return __var("gtts:events::isNumber")(value);
}

function isMap(value: Any): Any {
  return __var("gtts:events::isMap")(value);
}

// The player's profile, nil before career_ready.
function player(): Any {
  return __var("gtts:career::profile")();
}

function unavailable(): Any {
  return __var("gtts:events::unavailable")();
}

// Before every change: the save is copied once, and the game told that there is something to save.
function keep(): void {
  __var("gtts:career::changing")();
}

// Whether `carId` is 1 to 64 of the characters a car id may hold.
function wellFormed(carId: Any): boolean {
  const letters: Any = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_.-";
  let i: int = 0;
  while (i <= 64) {
    const letter: Any = carId.substr(i, 1);
    if (letter == "") {
      return i > 0;
    }
    // The game's rfind searches from the front.
    if (letters.rfind(letter) == -1) {
      return false;
    }
    i = i + 1;
  }
  return false;
}

// The game's code of the car `carId`, or the error to answer. The natives fault on a value that is not a text, so
// nothing else may reach them.
function find(carId: Any): Any {
  if (!isText(carId)) {
    return fail("invalid_car_id", "invalid carId");
  }
  const code: Any = __var("main::gtengine::MSpecDB::getCarCode")(carId);
  if (code != __var("main::gtengine::MSpecDB::NO_CODE64")) {
    return good(code);
  }
  if (!wellFormed(carId)) {
    return fail("invalid_car_id", "invalid carId: " + carId);
  }
  return fail("unknown_car", "unknown car: " + carId);
}

// A catalogue number, 0 where the game shows none.
function amount(text: Any): int {
  const clean: Any = __var("gtts:events::catalogText")(text);
  return clean == "" ? 0 : clean.toInt();
}

// The player's garage, nil while the game has no profile yet (game_start).
function playerGarage(): Any {
  const owner: Any = player();
  return owner == null ? null : owner.garage;
}

function currentCar(): Any {
  const garage: Any = playerGarage();
  if (garage == null) {
    return unavailable();
  }
  const riding: Any = garage.getRidingCar();
  const label: Any = riding.getCarLabel();
  if (label == "" || label == "no such car") {
    return good(__var("gtts:events::newCarView")("", "", 0));
  }
  return good(__var("gtts:events::newCarView")(label, __var("main::gtengine::MSpecDB::getCarName")(label), riding.color));
}

// The garage counts a car per colour. Without a colour the car being driven keeps its own, and of another car the first
// colour owned is taken. The race takes its car from the game context, not from the garage, and opening Single Player takes it
// from the arcade car, the player's last choice there.
function selectCar(carId: Any, wanted: Any): Any {
  const found: Any = find(carId);
  if (!found.ok) {
    return found;
  }
  const paint: Any = colourOf(found.value, wanted);
  if (paint < 0) {
    return noColour(carId);
  }
  const garage: Any = playerGarage();
  if (garage == null) {
    return unavailable();
  }
  const riding: Any = garage.getRidingCar();
  let chosen: boolean = false;
  if (riding.getCarLabel() == carId && (wanted == null || riding.color == paint)) {
    chosen = garage.rideCar(riding);
  }
  if (!chosen && wanted != null) {
    chosen = garage.rideCar(found.value, paint);
  }
  let colour: int = 0;
  while (!chosen && wanted == null && colour < __var("main::gtengine::MSpecDB::getCarVariation")(found.value)) {
    chosen = garage.rideCar(found.value, colour);
    colour = colour + 1;
  }
  if (!chosen) {
    return fail("car_not_in_garage", "car not in garage: " + carId);
  }
  __var("main::GlobalStatus::game_context").setCar(garage.getRidingCar());
  __var("main::GlobalStatus::game_context").setArcadeCar(garage.getRidingCar());
  __var("gtts:ui::trace")("car select " + carId);
  return good(null);
}

function addGarageCar(carId: Any): Any {
  const found: Any = find(carId);
  if (!found.ok) {
    return found;
  }
  const garage: Any = playerGarage();
  if (garage == null) {
    return unavailable();
  }
  if (garage.hasCar(found.value)) {
    return fail("car_already_in_garage", "car already in garage: " + carId);
  }
  keep();
  garage.addCar(found.value, 0);
  __var("gtts:ui::trace")("car add " + carId);
  return good(null);
}

// Takes one car away, in the first colour owned.
function removeGarageCar(carId: Any): Any {
  const found: Any = find(carId);
  if (!found.ok && found.code == "invalid_car_id") {
    return found;
  }
  const garage: Any = playerGarage();
  if (garage == null) {
    return unavailable();
  }
  let gone: boolean = false;
  if (found.ok) {
    let colour: int = 0;
    while (!gone && colour < __var("main::gtengine::MSpecDB::getCarVariation")(found.value)) {
      keep();
      gone = garage.removeCar(found.value, colour);
      colour = colour + 1;
    }
  }
  if (!gone) {
    return fail("car_not_in_garage", "car not in garage: " + carId);
  }
  // The garage would go on naming a car being driven that is no longer in it.
  if (!garage.rideCar(garage.getRidingCar())) {
    garage.rideCar(__var("main::gtengine::MSpecDB::NO_CODE64"), 0);
  }
  __var("gtts:ui::trace")("car remove " + carId);
  return good(null);
}

function carSpec(carId: Any): Any {
  const found: Any = find(carId);
  if (!found.ok) {
    return found;
  }
  const code: Any = found.value;
  const spec: Any = __var("gtts:events::newCarSpec")(carId, __var("main::gtengine::MSpecDB::getCarName")(code));
  spec.price = __var("main::gtengine::MSpecDB::getCarPrice")(code);
  spec.sellPrice = __var("main::gtengine::MSpecDB::getCarSellPrice")(code);
  spec.year = __var("main::gtengine::MSpecDB::getCarYear")(code);
  spec.countryCode = __var("main::gtengine::MSpecDB::getCarCountry")(code);
  spec.makerLabel = __var("main::gtengine::MSpecDB::getMakerLabel")(code);
  spec.tunerLabel = __var("main::gtengine::MSpecDB::getTunerLabel")(code);
  spec.category = __var("main::gtengine::MSpecDB::getCarCategory")(code);
  spec.drivetrain = __var("gtts:events::catalogText")(__var("main::gtengine::MSpecDB::getCarDriveTrain")(code));
  spec.displacement = __var("gtts:events::catalogText")(__var("main::gtengine::MSpecDB::getCarCatalogDisplacement")(code, 0));
  spec.massKg = amount(__var("main::gtengine::MSpecDB::getCarCatalogMs")(code, 0));
  spec.lengthMm = amount(__var("main::gtengine::MSpecDB::getCarCatalogLength")(code, 0));
  spec.widthMm = amount(__var("main::gtengine::MSpecDB::getCarCatalogWidth")(code, 0));
  spec.heightMm = amount(__var("main::gtengine::MSpecDB::getCarCatalogHeight")(code, 0));
  // The catalogue gives power and torque in the units the player chose: read them in PS and kgfm (unit 0) and put
  // the player's back, with nothing in between that can leave the function.
  const power: Any = __var("main::pdiext::MUnit::GetCurrentUnitOfPower")();
  const torque: Any = __var("main::pdiext::MUnit::GetCurrentUnitOfTorque")();
  __var("main::pdiext::MUnit::SetUnitOfPower")(0);
  __var("main::pdiext::MUnit::SetUnitOfTorque")(0);
  const strength: Any = __var("main::gtengine::MSpecDB::getCarCatalogPs")(code, 0);
  spec.torque = __var("main::gtengine::MSpecDB::getCarCatalogTq")(code, 0);
  __var("main::pdiext::MUnit::SetUnitOfPower")(power);
  __var("main::pdiext::MUnit::SetUnitOfTorque")(torque);
  // Never through the field itself: once it holds a text, a number put there becomes one too.
  spec.powerPs = amount(strength);
  spec.torque = __var("gtts:events::catalogText")(spec.torque);
  return good(spec);
}

function carPrice(carId: Any): Any {
  const found: Any = find(carId);
  if (!found.ok) {
    return found;
  }
  return good(__var("main::gtengine::MSpecDB::getCarPrice")(found.value));
}

// The colour a mod names (0 when it names none), or -1 when the car has no such colour.
function colourOf(code: Any, colour: Any): Any {
  if (colour == null) {
    return 0;
  }
  if (!isInt(colour) || colour < 0 || colour >= __var("main::gtengine::MSpecDB::getCarVariation")(code)) {
    return -1;
  }
  return colour.toInt();
}

function noColour(carId: Any): Any {
  return fail("invalid_colour", "no such colour of " + carId);
}

// A sum of credits a mod may name.
function isMoney(value: Any): boolean {
  return isInt(value) && value >= 0 && value <= 999999999;
}

// The brand the menus show a car under: two of the game's are folded into others (MakerUtil).
function brandOf(code: Any): Any {
  const brand: Any = __var("main::gtengine::MSpecDB::getTunerLabel")(code);
  if (brand == "au_ford") {
    return "ford";
  }
  return brand == "nothing" ? "polyphony" : brand;
}

function cars(filter: Any): Any {
  if (filter != null && !isMap(filter)) {
    return fail("invalid_filter", "the filter must be an object");
  }
  let maker: Any = null;
  let country: Any = null;
  let drivetrain: Any = null;
  let least: Any = null;
  let most: Any = null;
  if (filter != null) {
    maker = filter["maker"];
    country = filter["country"];
    drivetrain = filter["drivetrain"];
    least = filter["minPowerPs"];
    most = filter["maxPowerPs"];
    if ((maker != null && !isText(maker)) || (country != null && !isText(country))
      || (drivetrain != null && !isText(drivetrain))) {
      return fail("invalid_filter", "maker, country and drivetrain are texts");
    }
    if ((least != null && !isNumber(least)) || (most != null && !isNumber(most))) {
      return fail("invalid_filter", "minPowerPs and maxPowerPs are numbers");
    }
  }
  const labels: Any = __var("main::gtengine::MSpecDB::getCarLabelList")();
  const out: Any = [] as Any;
  // The catalogue gives power in the player's unit: read it in PS and put the player's back.
  const unit: Any = __var("main::pdiext::MUnit::GetCurrentUnitOfPower")();
  __var("main::pdiext::MUnit::SetUnitOfPower")(0);
  let i: int = 0;
  while (i < labels.size) {
    const code: Any = __var("main::gtengine::MSpecDB::getCarCode")(labels[i]);
    let take: boolean = true;
    if (maker != null && brandOf(code) != maker) {
      take = false;
    }
    if (take && country != null && __var("main::gtengine::MSpecDB::getCarCountry")(code) != country) {
      take = false;
    }
    if (take && drivetrain != null
      && __var("gtts:events::catalogText")(__var("main::gtengine::MSpecDB::getCarDriveTrain")(code)) != drivetrain) {
      take = false;
    }
    if (take && (least != null || most != null)) {
      const power: Any = amount(__var("main::gtengine::MSpecDB::getCarCatalogPs")(code, 0));
      if ((least != null && power < least) || (most != null && (power > most || power == 0))) {
        take = false;
      }
    }
    if (take) {
      out.push(labels[i]);
    }
    i = i + 1;
  }
  __var("main::pdiext::MUnit::SetUnitOfPower")(unit);
  return good(out);
}

function makers(): Any {
  const labels: Any = __var("main::gtengine::MSpecDB::getCarLabelList")();
  const seen: Any = __var("System::Map")();
  const out: Any = [] as Any;
  let i: int = 0;
  while (i < labels.size) {
    const code: Any = __var("main::gtengine::MSpecDB::getCarCode")(labels[i]);
    const maker: Any = brandOf(code);
    if (seen[maker] == null) {
      seen[maker] = true;
      const name: Any = __var("gtts:events::answer")(__var("gtts:events::host")("cars.makerName", [maker] as Any));
      out.push({ makerId: maker, name: name.ok ? name.value : maker,
        country: __var("main::gtengine::MSpecDB::getCarCountry")(code) });
    }
    i = i + 1;
  }
  return good(out);
}

function colours(carId: Any): Any {
  const found: Any = find(carId);
  if (!found.ok) {
    return found;
  }
  const code: Any = found.value;
  const count: Any = __var("main::gtengine::MSpecDB::getCarVariation")(code);
  const out: Any = [] as Any;
  let i: int = 0;
  while (i < count) {
    out.push({ index: i, name: __var("main::gtengine::MSpecDB::getCarColorName")(code, i) });
    i = i + 1;
  }
  return good(out);
}

// Adds one car, or says why not.
function park(owner: Any, code: Any, colour: Any, carId: Any): Any {
  const garage: Any = owner.garage;
  const had: Any = garage.getCarCount(code, colour);
  if (had >= garage.getOneCarMax()) {
    return fail("garage_full", "no room for another " + carId + " in this colour");
  }
  keep();
  garage.addCar(code, colour);
  if (garage.getCarCount(code, colour) == had) {
    return fail("garage_full", "the garage takes no more cars");
  }
  return null;
}

function giveCar(carId: Any, colour: Any): Any {
  const found: Any = find(carId);
  if (!found.ok) {
    return found;
  }
  const paint: Any = colourOf(found.value, colour);
  if (paint < 0) {
    return noColour(carId);
  }
  const owner: Any = player();
  if (owner == null) {
    return unavailable();
  }
  const refused: Any = park(owner, found.value, paint, carId);
  if (refused != null) {
    return refused;
  }
  __var("gtts:ui::trace")("car give " + carId);
  return good(null);
}

function buyCar(carId: Any, colour: Any, price: Any): Any {
  const found: Any = find(carId);
  if (!found.ok) {
    return found;
  }
  const paint: Any = colourOf(found.value, colour);
  if (paint < 0) {
    return noColour(carId);
  }
  if (price != null && !isMoney(price)) {
    return fail("invalid_price", "the price is a whole number from 0 to 999999999");
  }
  const owner: Any = player();
  if (owner == null) {
    return unavailable();
  }
  const cost: Any = price == null ? __var("main::gtengine::MSpecDB::getCarPrice")(found.value) : price;
  if (owner.cash < cost) {
    return fail("not_enough_credits", carId + " costs " + cost);
  }
  const refused: Any = park(owner, found.value, paint, carId);
  if (refused != null) {
    return refused;
  }
  __var("gtts:career::balance")(owner, owner.cash - cost);
  owner.calendar.putGarageEvent("BUY_NEW", found.value, paint);
  __var("gtts:ui::trace")("car buy " + carId);
  return good(null);
}

function sellCar(carId: Any, colour: Any, price: Any): Any {
  const found: Any = find(carId);
  if (!found.ok) {
    return found;
  }
  const paint: Any = colourOf(found.value, colour);
  if (colour == null || paint < 0) {
    return noColour(carId);
  }
  if (price != null && !isMoney(price)) {
    return fail("invalid_price", "the price is a whole number from 0 to 999999999");
  }
  const owner: Any = player();
  if (owner == null) {
    return unavailable();
  }
  const garage: Any = owner.garage;
  const code: Any = found.value;
  const had: Any = garage.getCarCount(code, paint);
  if (had == 0) {
    return fail("car_not_in_garage", "car not in garage: " + carId);
  }
  if (garage.getMyAllCarCount() <= 1) {
    return fail("last_car", "the last car of the garage is not sold");
  }
  const gain: Any = price == null ? __var("main::gtengine::MSpecDB::getCarSellPrice")(code) : price;
  keep();
  garage.removeCar(code, paint);
  if (garage.getCarCount(code, paint) == had) {
    return fail("car_not_in_garage", "the garage kept " + carId);
  }
  // The garage would go on naming a car being driven that is no longer in it.
  if (!garage.rideCar(garage.getRidingCar())) {
    garage.rideCar(__var("main::gtengine::MSpecDB::NO_CODE64"), 0);
  }
  const most: Any = __var("gtts:career::limit")();
  let cash: Any = owner.cash + gain;
  if (cash > most) {
    cash = owner.cash > most ? owner.cash : most;
  }
  __var("gtts:career::balance")(owner, cash);
  __var("gtts:ui::trace")("car sell " + carId);
  return good(null);
}

// The brands of a day, as the dealer page reads them (DealerRoot.load_carsets): the list of the player's kind of
// garage, one entry every two days.
function dealers(day: Any): Any {
  if (day != null && (!isInt(day) || day < 1)) {
    return fail("invalid_day", "the day is a whole number from 1");
  }
  const owner: Any = player();
  if (owner == null) {
    return unavailable();
  }
  const today: Any = day == null ? owner.calendar.getGameDay() : day.toInt() - 1;
  const path: Any = ("/textdata/gt5m/buy_car/carsetlist%03d.xml").format(owner.garage_type);
  const out: Any = [] as Any;
  if (!__var("main::pdistd::Exist")(path)) {
    return good(out);
  }
  const sets: Any = __var("main::pdiapp::XmlUtil::load")(path)["BuyCarData"][0]["carsets"];
  const set: Any = sets[today > 0 ? (today / 2) % sets.size : 0]["carset"];
  let i: int = 0;
  while (i < set.size) {
    const maker: Any = set[i].getAttributeMap()["code"];
    if (out.indexOf(maker) < 0) {
      out.push(maker);
    }
    i = i + 1;
  }
  return good(out);
}

// Whether the menus' current car is this car in this colour.
function isCurrent(code: Any, colour: Any): boolean {
  const context: Any = __var("main::GlobalStatus::game_context");
  if (context == null) {
    return false;
  }
  const cp: Any = context.getCar();
  return cp != null && cp.getCarCode() == code && cp.color == colour;
}

// The settings an owned car is driven with: the current car's, else its favourite's, else the car's own.
function parameterOf(garage: Any, code: Any, colour: Any): Any {
  if (isCurrent(code, colour)) {
    return __var("main::GlobalStatus::game_context").getCar();
  }
  if (garage.hasFavorite(code, colour)) {
    return garage.getFavorite(code, colour);
  }
  const cp: Any = __var("main::gtengine::MCarParameter")(code);
  cp.color = colour;
  return cp;
}

// The garage and the car parameter of an owned car, or the failure to answer.
function owned(carId: Any, colour: Any): Any {
  const found: Any = find(carId);
  if (!found.ok) {
    return found;
  }
  const paint: Any = colourOf(found.value, colour);
  if (colour == null || paint < 0) {
    return noColour(carId);
  }
  const owner: Any = player();
  if (owner == null) {
    return unavailable();
  }
  if (owner.garage.getCarCount(found.value, paint) == 0) {
    return fail("car_not_in_garage", "car not in garage: " + carId);
  }
  return good({ garage: owner.garage, code: found.value, colour: paint,
    cp: parameterOf(owner.garage, found.value, paint) });
}

function setup(carId: Any, colour: Any): Any {
  const car: Any = owned(carId, colour);
  if (!car.ok) {
    return car;
  }
  return good(__var("gtts:setup::read")(car.value["cp"]));
}

// The game keeps the settings of an owned car in its favourite, so setting one makes it a favourite.
function setSetup(carId: Any, colour: Any, values: Any): Any {
  const car: Any = owned(carId, colour);
  if (!car.ok) {
    return car;
  }
  if (!isMap(values)) {
    return fail("invalid_setup", "the setup must be an object");
  }
  // A field the game does not have is a mistake to tell, not to pass over.
  const unknown: Any = __var("gtts:events::answer")(__var("gtts:events::host")("cars.unknownSetting", [values] as Any));
  if (unknown.ok && isText(unknown.value)) {
    return fail("invalid_setup", "no such setting: " + unknown.value);
  }
  const garage: Any = car.value["garage"];
  const code: Any = car.value["code"];
  const paint: Any = car.value["colour"];
  const cp: Any = car.value["cp"];
  const favourite: boolean = garage.hasFavorite(code, paint);
  if (!favourite && garage.getCarCountFavorite() >= garage.getFavoriteSize()) {
    return fail("favourites_full", "the game keeps settings in a favourite, and all favourites are taken");
  }
  keep();
  const set: Any = __var("gtts:setup::apply")(cp, values, true);
  if (!set.ok) {
    return set;
  }
  if (!favourite) {
    garage.pushFavorite(cp);  // makes the place; the settings go in by the next line
  }
  garage.updateParamForFavorite(cp);
  if (isCurrent(code, paint)) {
    const context: Any = __var("main::GlobalStatus::game_context");
    context.setCar(cp);
    context.setArcadeCar(cp);
  }
  __var("gtts:ui::trace")("car setup " + carId);
  return good(null);
}

function setupLimits(carId: Any): Any {
  const found: Any = find(carId);
  if (!found.ok) {
    return found;
  }
  return good(__var("gtts:setup::limits")(__var("main::gtengine::MCarParameter")(found.value)));
}
