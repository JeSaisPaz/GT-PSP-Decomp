// The races, trials and challenges mods launch (runtime/mod/gtts/launch.ts), run as plain TypeScript beside a race
// made up here: what a mod may ask for, and how a run on the track is judged.
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { load } from './game.mjs';

// The VM's lists and maps know their kind and size.
const own = (type, name, value) => Object.defineProperty(type.prototype, name, { configurable: true, ...value });
own(Object, 'isInstanceOf', { value(wanted) { return wanted === (Array.isArray(this) ? 'Array' : typeof this === 'function' ? 'Function' : 'Map'); } });
own(Boolean, 'isInstanceOf', { value: (wanted) => wanted === 'Bool' });
own(Array, 'size', { get() { return this.length; } });
own(String, 'size', { get() { return Buffer.byteLength(this.valueOf()); } });
own(String, 'beginWith', { value(start) { return this.startsWith(start); } });
for (const name of ['toFloat', 'toDouble']) own(Number, name, { value() { return +this; } });
own(String, 'toInt', { value() { return parseInt(this, 10); } });
own(Number, 'toInt', { value() { return Math.trunc(this); } });

const events = load('events.ts');

/** The library with a race of `cars` (0 the player, on the grid's last place) under it. */
function world() {
  const told = [], frames = [], left = [];
  const w = { cars: [], order: [], total: 0, best: 0, replay: false, told, left };
  const failure = (code, message) => ({ ok: false, code, message });
  const success = (value) => ({ ok: true, value });
  const cars = { s2000_99: 1, midget: 2 };
  const kept = { quicktune_tcs: 2 };
  const options = { course: 5, game_mode: 'menu', license_id: 3, assist_asm: 1, assist_tcs: 2, getCar: () => kept, battle_phase: 0 };
  const page = {
    quit: () => left.push('quit'),
    onComplete: () => live.completed(),
    onDisqualify: () => live.disqualified(),
  };
  const live = load('launch.ts', {
    'System::Array': 'Array', 'System::Bool': 'Bool',
    'main::GlobalStatus::game_context': options,
    'main::RaceOperator': { getTargetSlot: () => w.cars.length - 1 },
    'main::ORG': { fetchRaceDisplay() {}, getCarOrderList: () => w.order, getRaceDisplayState: () => ({ drift_total_score: w.drift, drift_best_score: 0 }), pauseRace: false },
    'main::sound': { play() {} },
    'main::PDINetwork': { isAdHocMatchingRunning: () => false },
    'main::GameSequence::getCurrentProject': () => 'arcade',
    'main::menu::MFunctionEvent': (work) => work,
    'main::gtengine::MCarParameter': () => ({}),
    'main::gtengine::MSpecDB::NO_CODE64': -1,
    'main::gtengine::MSpecDB::getCourseCode': (label) => (label === 'suzuka' ? 7 : -1),
    'main::gtengine::MSpecDB::getCourseLabel': () => 'suzuka',
    'main::gtengine::MSpecDB::canRun': () => true,
    'main::gtengine::MSpecDB::getCarVariation': () => 3,
    'main::gtengine::MSpecDB::getCourseCondition': () => 0,
    'main::gtengine::MSpecDB::getCarCatalogLength': () => '4400',
    'main::gtengine::MSpecDB::getCarCatalogWidth': () => '1800',
    'main::pdiapp::XmlUtil::loadCourseMap': () => ({ map: { 7: { length: '2000', has_reverse: 'true' } } }),
    'gtts:career::profile': () => ({ garage: {}, option: { active_steering: 1 } }),
    'gtts:cars::find': (id) => (id in cars ? success(cars[id]) : failure('unknown_car', '')),
    'gtts:cars::amount': Number,
    'gtts:setup::apply': (car, setup) => (setup.springFront > 10 ? failure('invalid_setup', '') : success(null)),
    'gtts:physics::checkPhysics': () => success(null),
    'gtts:events::isInt': events.isInt, 'gtts:events::isNumber': events.isNumber,
    'gtts:events::failure': failure, 'gtts:events::success': success, 'gtts:events::owner': () => 0, 'gtts:events::launched': () => {},
    'gtts:std::text_length': (s) => [...s].length,
    'gtts:events::racing': () => false, 'gtts:events::replaying': () => w.replay, 'gtts:events::onFrame': (work) => frames.push(work),
    'gtts:events::call': (mod, handler, payload) => handler(payload),
    'gtts:events::host': (name, args) => ({
      'race.car': () => (w.cars[args[1]] ? success(w.cars[args[1]]) : failure('invalid_index', '')),
      'race.lap': () => ({ total: w.total, best: w.best }),
      'core.callable': () => typeof args[0] === 'function',
    })[name](),
    'gtts:ui::trace': () => {},
    'gtts:gameplay::Opponent': 'Opponent',
    '__projects__::RaceProject': { load() {} },
    '__projects__::RaceProject::RaceRoot': page,
  });
  live.menu({ pushEvent() {} }, 'GTTopRoot');
  Object.assign(w, {
    live, options,
    /** Launches a challenge and puts it on the track. */
    challenge(spec) {
      const done = live.challenge({ courseId: 'suzuka', carId: 's2000_99', onEnd: (r) => told.push(r), ...spec });
      assert.equal(done.ok, true, done.code + ': ' + done.message);
      live.page(live.running().goal === 'drift_points' ? 'QuickDriftAttackRoot' : 'QuickArcadeRoot');
      live.menu({ pushEvent() {} }, 'OnboardMeterRoot');
      live.begin();
    },
    frame(ms = 16) { for (const work of frames) work(ms); },
    /** The run leaves the track and its page opens again: what the mod is told. */
    end(place = -1, forced = true) {
      live.measure(place, forced);
      live.menu({}, live.running().goal === 'drift_points' ? 'QuickDriftAttackRoot' : 'QuickArcadeRoot');
      return told.at(-1);
    },
  });
  return w;
}

const car = (more = {}) => ({ x: 0, z: 0, heading: 0, speedKmh: 0, gear: 1, distance: 0, lapTimeMs: 1, offTrack: false, ...more });

test('what a mod may not ask for is refused by its code', () => {
  const { live } = world();
  const race = { courseId: 'suzuka', laps: 1, opponents: [], playerCarId: 's2000_99' };
  const trial = { courseId: 'suzuka', carId: 's2000_99' };
  const goal = { kind: 'speed', value: 100 };
  const one = { carId: 'midget', aiSkill: 5 };
  for (const [call, spec, code] of [
    ['race', undefined, 'invalid_race'], ['race', 5, 'invalid_race'], ['race', [], 'invalid_race'],
    ['race', { ...race, courseId: 'nowhere' }, 'invalid_course'], ['race', { ...race, courseId: 7 }, 'invalid_course'],
    ['race', { ...race, laps: 0 }, 'invalid_laps'], ['race', { ...race, laps: 1.5 }, 'invalid_laps'],
    ['race', { ...race, playerCarId: 'boat' }, 'invalid_car'],
    ['race', { ...race, opponents: [one, one, one, one] }, 'invalid_opponent'],
    ['race', { ...race, opponents: [{ ...one, colour: 3 }] }, 'invalid_opponent'],
    ['race', { ...race, opponents: [{ ...one, braking: 101 }] }, 'invalid_opponent'],
    ['race', { ...race, opponents: [{ ...one, setup: { springFront: 11 } }] }, 'invalid_setup'],
    ['race', { ...race, playerSetup: { springFront: 11 } }, 'invalid_setup'],
    ['race', { ...race, startType: 1 }, 'invalid_start_type'], ['race', { ...race, startType: 'flying' }, 'invalid_start_type'],
    ['race', { ...race, rules: { boost: 6 } }, 'invalid_rules'], ['race', { ...race, rules: { collisions: 0 } }, 'invalid_rules'],
    ['challenge', { ...trial, goal: { kind: 'speed', value: 0.5 } }, 'invalid_goal'], ['race', { ...race, prizes: [-1] }, 'invalid_prize'], ['race', { ...race, onEnd: 'x' }, 'invalid_handler'],
    ['timeTrial', { ...trial, timeLimitSeconds: 3601 }, 'invalid_time_limit'], ['timeTrial', { ...trial, ghost: 1 }, 'invalid_race'],
    ['driftTrial', { ...trial, fullLap: 'yes' }, 'invalid_race'], ['driftTrial', { ...trial, assists: { tcs: 11 } }, 'invalid_assists'],
    ['challenge', trial, 'invalid_goal'], ['challenge', { ...trial, goal: { kind: 'win', value: 1 } }, 'invalid_goal'],
    ['challenge', { ...trial, goal: { kind: 'position', value: 1 } }, 'invalid_goal'],
    ['challenge', { ...trial, goal: { kind: 'stop_in_zone', value: 20 } }, 'invalid_goal'],
    ['challenge', { ...trial, goal, startAt: 2001 }, 'invalid_place'], ['challenge', { ...trial, goal, finishAt: -1 }, 'invalid_place'],
    ['challenge', { ...trial, goal, failOn: ['time'] }, 'invalid_fail_on'], ['challenge', { ...trial, goal, text: 'x'.repeat(201) }, 'invalid_race'],
  ]) {
    const got = live[call](spec);
    assert.equal(got.ok ? 'ok' : got.code, code, call + ' ' + JSON.stringify(spec));
  }
  assert.equal(live.challenge({ ...trial, goal, text: '\u00e9'.repeat(200) }).ok, true);
  assert.equal(live.race(race).code, 'race_in_progress');
  assert.equal(world().live.race(race).ok, true);
});

test('outside the career menus nothing starts', () => {
  const { live } = world();
  const race = { courseId: 'suzuka', laps: 1, opponents: [], playerCarId: 's2000_99' };
  live.menu(null, null);
  assert.equal(live.race(race).code, 'unavailable');
  live.menu({}, 'LicenseRoot');
  assert.equal(live.race(race).code, 'wrong_menu');
});

test('a goal the library watches ends the run three seconds later', () => {
  const w = world();
  w.cars = [car({ speedKmh: 99 })];
  w.challenge({ goal: { kind: 'speed', value: 100 } });
  w.frame();
  assert.equal(w.live.running().reached, null);
  w.cars[0].speedKmh = 101.5;
  w.frame();
  w.frame(2999);
  assert.deepEqual(w.left, []);
  w.cars[0].speedKmh = 20;
  w.frame(2);
  assert.deepEqual(w.left, ['quit']);
  const r = w.end();
  assert.deepEqual([r.finished, r.value, r.timeMs, r.reason], [true, 101.5, 1, '']);
});

test('a time and a place are judged at the finish', () => {
  for (const [total, finished] of [[25000, true], [25001, false]]) {
    const w = world();
    w.cars = [car()];
    w.challenge({ finishAt: 400, goal: { kind: 'time', value: 25 } });
    w.total = total;
    assert.equal(w.live.completed(), finished);
    const r = w.end();
    assert.deepEqual([r.finished, r.reason], [finished, finished ? '' : 'missed']);
  }
  for (const [order, finished] of [[[1, 0], true], [[0, 1], false]]) {
    const w = world();
    w.cars = [car(), car()];
    w.challenge({ goal: { kind: 'position', value: 1 }, opponents: [{ carId: 'midget', aiSkill: 5 }] });
    w.order = order;
    assert.equal(w.live.completed(), finished);
    assert.deepEqual([...w.end().order], finished ? [0, 1] : [1, 0]);
  }
});

test('overtakes count from the start, not from the seconds before it', () => {
  const w = world();
  w.cars = [car({ lapTimeMs: 0 }), car({ x: 50 }), car({ x: 90 })];
  w.challenge({ goal: { kind: 'overtakes', value: 1 }, opponents: [{ carId: 'midget', aiSkill: 5 }, { carId: 'midget', aiSkill: 5 }] });
  w.order = [0, 1, 2];
  w.frame();
  w.order = [0, 2, 1];
  w.cars[0].lapTimeMs = 5;
  w.frame();
  w.frame();
  assert.equal(w.live.running().reached, null);
  w.order = [2, 0, 1];
  w.frame();
  assert.equal(w.end().value, 1);
});

test('two cars touch when their bodies do, however they stand', () => {
  for (const [x, z, heading, touch] of [
    [0, 4.3, 0, true], [0, 4.8, 0, false], [1.8, 0, 0, true], [2.1, 0, 0, false],
    [0, 3.0, Math.PI / 2, true], [0, 3.5, Math.PI / 2, false],
  ]) {
    const w = world();
    w.cars = [car(), car({ x, z, heading })];
    w.challenge({ goal: { kind: 'speed', value: 300 }, failOn: ['car'], opponents: [{ carId: 'midget', aiSkill: 5 }] });
    w.frame();
    assert.equal(w.live.running().failed, touch ? 'car' : '', [x, z, heading].join());
  }
});

test('a spin is a car that travels against its nose, not one in reverse gear', () => {
  for (const [heading, gear, spun] of [[0, 2, false], [Math.PI, 2, true], [Math.PI, 0, false], [Math.PI / 2, 2, false], [-Math.PI, 2, true]]) {
    const w = world();
    w.cars = [car({ speedKmh: 60, heading, gear })];
    w.challenge({ goal: { kind: 'speed', value: 300 }, failOn: ['spin'] });
    w.frame();
    w.cars[0].z = -0.3;  // where a heading of 0 leads
    w.frame();
    assert.equal(w.live.running().failed, spun ? 'spin' : '', heading + ' ' + gear);
  }
});

test('the game says that a run failed, the library why', () => {
  for (const [failOn, state, reason] of [
    [['wall'], {}, 'wall'], [['off_track'], {}, 'off_track'], [['off_track', 'wall'], { offTrack: true }, 'off_track'],
    [['off_track', 'wall'], {}, 'wall'],
  ]) {
    const w = world();
    w.cars = [car(state)];
    w.challenge({ goal: { kind: 'speed', value: 300 }, failOn });
    w.live.disqualified();
    assert.equal(w.end().reason, reason);
  }
  const w = world();
  w.cars = [car({ distance: 401 })];
  w.challenge({ finishAt: 380, goal: { kind: 'stop_in_zone', value: 20 }, failOn: ['wall'] });
  w.live.disqualified();
  assert.equal(w.end().reason, 'missed');
});

test('each run is told once, a restarted one again, and one left without a run too', () => {
  const w = world();
  w.cars = [car()];
  w.challenge({ goal: { kind: 'speed', value: 100 } });
  assert.equal(w.end().reason, 'left');
  w.live.menu({}, 'QuickArcadeRoot');
  assert.equal(w.told.length, 1);
  w.live.menu({}, 'OnboardMeterRoot');
  w.live.begin();
  w.live.lost('time');
  assert.equal(w.end().reason, 'time');
  w.live.finish();
  assert.equal(w.told.length, 2);
  assert.equal(w.live.running(), null);
  w.live.menu({ pushEvent() {} }, 'GTTopRoot');
  w.challenge({ goal: { kind: 'speed', value: 100 } });
  w.live.finish();
  assert.deepEqual(w.told.map((r) => r.reason), ['left', 'time', 'left']);
});

test('in a replay nothing is judged', () => {
  const w = world();
  w.cars = [car({ speedKmh: 200 })];
  w.challenge({ goal: { kind: 'speed', value: 100 } });
  w.replay = true;
  w.frame();
  assert.equal(w.live.running().reached, null);
});

test('what each mod asks for the next single race counts, the last mod\'s and the changes of none among it', () => {
  const made = [];
  const live = load('gameplay.ts', {
    'gtts:events::owner': events.owner, 'gtts:events::host': events.host,
    'gtts:events::success': events.success, 'gtts:events::failure': events.failure,
    'gtts:launch::fresh': () => ({ laps: null, limit: null, assists: null, opponents: null }),
    'gtts:launch::amount': (value) => value,
    'gtts:launch::running': () => null,
    'gtts:launch::change': (race, next) => made.push([next.laps, next.limit]),
  });
  for (const mod of [32, 33, 35, -1]) {
    events.own(mod);
    assert.equal(live.setLapLimit(40 + mod).ok, true);
    live.change({});
    events.own(32);
    live.setTimeLimit(7);  // the same mod as none, once
    events.own(mod);
    live.setLapLimit(40 + mod);
    live.change({});
  }
  assert.deepEqual(made, [32, 33, 35, -1].flatMap((mod) => [[40 + mod, null], [40 + mod, 7]]));
  events.own(-1);
  live.setLapLimit(1);
  events.own(32);
  live.setLapLimit(2);
  events.own(-1);
  live.change({});
  assert.deepEqual(made.at(-1), [1, null]);
});
