// gtts:cars of the prelude (runtime/mod/gtts/cars.ts), run as plain JavaScript on a game that knows
// only the names the real one registers: a misspelt native fails here, as it would end the game
// there. Its answers must be those of the double the library's examples run on.
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { createCarsDouble } from '../../lib/tests/doubles.mjs';
import { load, long } from './game.mjs';

const NO_CODE = -1;

// Every value of the game's VM answers isInstanceOf, and its texts have these methods.
Object.defineProperty(Object.prototype, 'isInstanceOf', { value: () => false, configurable: true, writable: true });
Object.defineProperty(String.prototype, 'rfind', { value: String.prototype.indexOf, configurable: true });
Object.defineProperty(String.prototype, 'toInt', { value() { return parseInt(this, 10); }, configurable: true });
Object.defineProperty(Number.prototype, 'toInt', { value() { return Math.trunc(this); }, configurable: true });

// The cars of the double, two colours each. `owned` maps a code to its count per colour.
function game({ owned = { 1: [1, 0] }, riding = [1, 0], profile = true, units = [0, 0] } = {}) {
  const ids = ['', 'car_compact', 'car_sport'];
  const module = createCarsDouble().module;
  const spec = (code) => module.carSpec(ids[code]).value;
  const parameter = ([code, colour]) => ({ code, colour, color: colour, getCarLabel: () => ids[code] ?? 'no such car' });
  const garage = {
    riding,
    getRidingCar: () => parameter(garage.riding),
    hasCar: (code) => (owned[code] ?? []).some((n) => n > 0),
    addCar: (code, colour) => { (owned[code] ??= [0, 0])[colour] += 1; return true; },
    removeCar: (code, colour) => (owned[code]?.[colour] > 0 ? (owned[code][colour] -= 1, true) : false),
    rideCar: (car, colour) => {
      const [code, paint] = typeof car === 'object' ? [car.code, car.colour] : [car, colour];
      if (code === NO_CODE) garage.riding = [NO_CODE, 0];
      if (!(owned[code]?.[paint] > 0)) return false;
      garage.riding = [code, paint];
      return true;
    },
  };
  const state = { garage, owned, units, racing: null, arcade: null };
  const MSpecDB = 'main::gtengine::MSpecDB::', MUnit = 'main::pdiext::MUnit::';
  const names = {
    'System::String': 'String', 'System::Int': 'Int', 'main::pdiext::MSystemPatch::pcHost': () => 0,
    'main::GlobalStatus::checkout': () => (profile ? { user_profile: { garage } } : null),
    'main::GlobalStatus::game_context': {
      setCar: (car) => { state.racing = [car.code, car.colour]; },
      setArcadeCar: (car) => { state.arcade = [car.code, car.colour]; },
    },
    [MSpecDB + 'NO_CODE64']: NO_CODE,
    [MSpecDB + 'getCarCode']: (id) => (assert.equal(typeof id, 'string'), ids.indexOf(id, 1)),
    [MSpecDB + 'getCarVariation']: () => 2,
    [MSpecDB + 'getCarName']: (car) => spec(typeof car === 'string' ? ids.indexOf(car) : car).name,
    [MSpecDB + 'getCarPrice']: (code) => spec(code).price,
    [MSpecDB + 'getCarSellPrice']: (code) => spec(code).sellPrice,
    [MSpecDB + 'getCarYear']: (code) => spec(code).year,
    [MSpecDB + 'getCarCountry']: (code) => spec(code).countryCode,
    [MSpecDB + 'getMakerLabel']: (code) => spec(code).makerLabel,
    [MSpecDB + 'getTunerLabel']: (code) => spec(code).tunerLabel,
    [MSpecDB + 'getCarCategory']: (code) => spec(code).category,
    [MSpecDB + 'getCarDriveTrain']: (code) => spec(code).drivetrain,
    [MSpecDB + 'getCarCatalogDisplacement']: (code) => spec(code).displacement,
    [MSpecDB + 'getCarCatalogMs']: (code) => String(spec(code).massKg),
    [MSpecDB + 'getCarCatalogLength']: (code) => String(spec(code).lengthMm),
    [MSpecDB + 'getCarCatalogWidth']: (code) => String(spec(code).widthMm),
    [MSpecDB + 'getCarCatalogHeight']: (code) => String(spec(code).heightMm),
    [MSpecDB + 'getCarCatalogPs']: (code) => String(Math.round(spec(code).powerPs * [1, 0.986, 0.7355][units[0]])),
    [MSpecDB + 'getCarCatalogTq']: (code) => (units[1] === 0 ? spec(code).torque : 'other unit'),
    [MUnit + 'GetCurrentUnitOfPower']: () => units[0],
    [MUnit + 'GetCurrentUnitOfTorque']: () => units[1],
    [MUnit + 'SetUnitOfPower']: (unit) => { units[0] = unit; },
    [MUnit + 'SetUnitOfTorque']: (unit) => { units[1] = unit; },
    'gtts:ui::trace': () => {},
  };
  for (const [name, value] of Object.entries(load('events.ts', names))) names['gtts:events::' + name] = value;
  names['gtts:events::careerStands'] = () => profile;
  for (const [name, value] of Object.entries(load('career.ts', names))) names['gtts:career::' + name] = value;
  const cars = load('cars.ts', names);
  return { cars, state };
}

const answer = (r) => (r.ok ? { ok: true, value: r.value && typeof r.value === 'object' ? { ...r.value } : r.value }
  : { ok: false, code: r.code });

test('the live script answers as the double does', () => {
  const { cars } = game();
  const double = createCarsDouble().module;
  const wrong = [null, undefined, 5, true, ['car_compact'], { carId: 'car_compact' }, () => {}, '', 'bad id',
    'caf\u00e9', 'a'.repeat(65)];
  const ids = ['a'.repeat(64), 'missing_car', 'car_compact', 'car_sport'];
  const steps = [['currentCar']];
  for (const id of [...wrong, ...ids]) for (const op of ['carSpec', 'carPrice', 'selectCar']) steps.push([op, id]);
  for (const id of [...wrong, 'missing_car']) for (const op of ['addGarageCar', 'removeGarageCar']) steps.push([op, id]);
  steps.push(['addGarageCar', 'car_sport'], ['addGarageCar', 'car_sport'], ['selectCar', 'car_sport'], ['currentCar'],
    ['selectCar', 'car_sport', 0], ['selectCar', 'car_sport', 1], ['selectCar', 'car_sport', 9], ['selectCar', 'car_sport', 'red'], ['currentCar'],
    ['removeGarageCar', 'car_compact'], ['currentCar'], ['removeGarageCar', 'car_sport'], ['currentCar'],
    ['removeGarageCar', 'car_sport'], ['selectCar', 'car_sport']);
  for (const [op, ...args] of steps)
    assert.deepEqual(answer(cars[op](...args)), answer(double[op](...args)), `${op}(${String(args[0]).slice(0, 20)})`);
});

test('a car owned in another colour is selected and removed, and the car driven keeps its colour', () => {
  const { cars, state } = game({ owned: { 1: [1, 1], 2: [0, 1] }, riding: [1, 1] });
  assert.ok(cars.selectCar('car_compact').ok);
  assert.deepEqual(state.racing, [1, 1]);
  assert.ok(cars.selectCar('car_sport').ok);
  assert.deepEqual([state.garage.riding, state.racing, state.arcade], [[2, 1], [2, 1], [2, 1]]);
  assert.ok(cars.removeGarageCar('car_sport').ok);
  assert.equal(cars.currentCar().value.carId, '');
  assert.equal(cars.removeGarageCar('car_sport').code, 'car_not_in_garage');
  assert.ok(cars.removeGarageCar('car_compact').ok && cars.removeGarageCar('car_compact').ok);
  assert.deepEqual(state.owned, { 1: [0, 0], 2: [0, 0] });
});

test('a colour can be read and picked, and one that is not owned changes nothing', () => {
  const { cars, state } = game({ owned: { 1: [1, 1], 2: [0, 1] }, riding: [1, 0] });
  assert.equal(cars.currentCar().value.colour, 0);
  assert.ok(cars.selectCar('car_compact', 1).ok);
  assert.deepEqual([cars.currentCar().value.colour, state.racing, state.arcade], [1, [1, 1], [1, 1]]);
  assert.ok(cars.selectCar('car_compact', 1).ok);
  assert.equal(cars.selectCar('car_sport', 0).code, 'car_not_in_garage');
  for (const wrong of [2, -1, 'red', 0.5]) assert.equal(cars.selectCar('car_compact', wrong).code, 'invalid_colour', String(wrong));
  assert.deepEqual([state.garage.riding, state.racing], [[1, 1], [1, 1]]);
  assert.ok(cars.selectCar('car_sport', 1).ok);
  assert.deepEqual([cars.currentCar().value.carId, cars.currentCar().value.colour], ['car_sport', 1]);
});

test('power and torque do not follow the units of the player, which stay', () => {
  const { cars, state } = game({ units: [2, 1] });
  const { powerPs, torque } = cars.carSpec('car_compact').value;
  assert.deepEqual([powerPs, torque, state.units], [120, '15.0', [2, 1]]);
});

test('before the game has a profile, what needs one is unavailable', () => {
  const { cars } = game({ profile: false });
  for (const [op, ...args] of [['currentCar'], ['selectCar', 'car_compact'], ['addGarageCar', 'car_sport'],
    ['removeGarageCar', 'car_compact']]) assert.equal(cars[op](...args).code, 'unavailable', op);
  assert.ok(cars.carPrice('car_compact').ok && cars.carSpec('car_compact').ok);
});

test('a long number of the game, as of its credits and days, is a whole number to every module', () => {
  const { cars } = game();
  assert.deepEqual([cars.colourOf(1, long(1)), cars.colourOf(1, long(2)), cars.isMoney(long(5)), cars.isMoney(long(-5))], [1, -1, true, false]);
  assert.equal(cars.dealers(long(0)).code, 'invalid_day');
  assert.equal(game({ profile: false }).cars.dealers(long(3)).code, 'unavailable');
});
