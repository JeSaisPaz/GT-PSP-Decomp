// Per-module test doubles for running GTTS library examples outside gtts-vm.
// Contract: mirrors runtime/mod/api/gtts_test_doubles.cpp (events) and the
// native error codes and semantics in gtts/lib/manifest.json.

export const EVENT_NAMES = ['game_start', 'menu_open', 'race_start', 'race_end', 'tile_press', 'frame'];

export function createEventsDouble() {
  const subs = new Map();
  const calls = [];
  const reportedErrors = [];
  let nextId = 1;

  const err = (code, message) => ({ ok: false, code, message });

  function subscribe(op, event, handler) {
    calls.push({ op, event });
    if (!EVENT_NAMES.includes(event)) {
      return err('invalid_event', 'unknown event: ' + String(event));
    }
    if (typeof handler !== 'function') {
      return err('invalid_handler', 'handler must be callable');
    }
    const id = nextId++;
    subs.set(id, { id, event, handler, once: op === 'once' });
    return { ok: true, value: id };
  }

  function off(id) {
    calls.push({ op: 'off', id });
    if (!Number.isInteger(id) || !subs.has(id)) {
      return err('invalid_subscription', 'unknown subscription: ' + String(id));
    }
    subs.delete(id);
    return { ok: true, value: null };
  }

  return {
    calls,
    reportedErrors,
    subscriptions() {
      return [...subs.values()].map((s) => ({ id: s.id, event: s.event, once: s.once }));
    },
    dispatch(event, payload) {
      const snapshot = [...subs.values()].filter((s) => s.event === event);
      for (const entry of snapshot) {
        if (!subs.has(entry.id)) continue;
        if (entry.once) subs.delete(entry.id);
        const result = entry.handler(payload);
        if (!result || result.ok !== true) {
          reportedErrors.push({
            id: entry.id,
            event,
            code: result && typeof result.code === 'string' ? result.code : 'handler_error',
            message: result && typeof result.message === 'string' ? result.message : 'handler returned an error result',
          });
        }
      }
    },
    module: {
      on(event, handler) { return subscribe('on', event, handler); },
      once(event, handler) { return subscribe('once', event, handler); },
      off(id) { return off(id); },
    },
  };
}

const TABLE_RE = /^[A-Za-z0-9_]{1,32}$/;
const ROW_RE = /^[A-Za-z0-9_.:-]{1,64}$/;
const KEY_RE = /^[A-Za-z0-9_.-]{1,64}$/;
const FIELD_RE = /^[A-Za-z_][A-Za-z0-9_]*$/;
const CAR_RE = /^[A-Za-z0-9_.-]{1,64}$/;
const LICENCE_RE = /^[a-z0-9_-]{1,32}$/;
const EVENT_RE = /^[A-Za-z0-9_.:-]{1,64}$/;

function validFields(fields) {
  if (!fields || typeof fields !== 'object' || Array.isArray(fields)) return false;
  const keys = Object.keys(fields);
  if (keys.length === 0) return false;
  for (const k of keys) {
    if (!FIELD_RE.test(k)) return false;
    const v = fields[k];
    if (!['string', 'number', 'boolean'].includes(typeof v)) return false;
    if (typeof v === 'number' && !Number.isFinite(v)) return false;
  }
  return true;
}

export function createDataDouble() {
  const calls = [];
  const patches = [];
  const err = (code, message) => ({ ok: false, code, message });
  const okNil = (op, fields) => ({ ok: true, value: null });
  function checkTable(table) {
    return TABLE_RE.test(table || '') ? null : err('invalid_table', 'invalid table: ' + String(table));
  }
  function record(op, fields) {
    const entry = { op, ok: fields.ok, code: fields.code || '' };
    calls.push(entry);
    return fields;
  }
  return {
    calls,
    patches,
    module: {
      specdbUpsert(table, rowId, fields) {
        let r = checkTable(table);
        if (!r && !ROW_RE.test(rowId || '')) r = err('invalid_row', 'invalid rowId: ' + String(rowId));
        if (!r && (!fields || typeof fields !== 'object' || Object.keys(fields).length === 0)) r = err('empty_fields', 'fields must not be empty');
        if (!r && !validFields(fields)) r = err('invalid_fields', 'invalid fields');
        if (!r) {
          patches.push({ format: 'gt.specdb.row.v1', table, ops: [{ op: 'upsert', row: rowId, fields }] });
          r = okNil();
        }
        return record('specdbUpsert', r);
      },
      specdbDelete(table, rowId) {
        let r = checkTable(table);
        if (!r && !ROW_RE.test(rowId || '')) r = err('invalid_row', 'invalid rowId: ' + String(rowId));
        if (!r) {
          patches.push({ format: 'gt.specdb.row.v1', table, ops: [{ op: 'delete', row: rowId }] });
          r = okNil();
        }
        return record('specdbDelete', r);
      },
      xmlListUpsert(table, key, fields) {
        let r = checkTable(table);
        if (!r && !KEY_RE.test(key || '')) r = err('invalid_key', 'invalid key: ' + String(key));
        if (!r && (!fields || typeof fields !== 'object' || Object.keys(fields).length === 0)) r = err('empty_fields', 'fields must not be empty');
        if (!r && !validFields(fields)) r = err('invalid_fields', 'invalid fields');
        if (!r) {
          patches.push({ format: 'gt.xmllist.v1', table, ops: [{ op: 'upsert', key, element: fields }] });
          r = okNil();
        }
        return record('xmlListUpsert', r);
      },
      xmlListDelete(table, key) {
        let r = checkTable(table);
        if (!r && !KEY_RE.test(key || '')) r = err('invalid_key', 'invalid key: ' + String(key));
        if (!r) {
          patches.push({ format: 'gt.xmllist.v1', table, ops: [{ op: 'delete', key }] });
          r = okNil();
        }
        return record('xmlListDelete', r);
      },
      textKeySet(table, key, value) {
        let r = checkTable(table);
        if (!r && !KEY_RE.test(key || '')) r = err('invalid_key', 'invalid key: ' + String(key));
        if (!r && (typeof value !== 'string' || value.length > 2048)) r = err('invalid_text', 'invalid text value');
        if (!r) {
          patches.push({ format: 'gt.strdb.v1', table, ops: [{ op: 'upsert', key, value }] });
          r = okNil();
        }
        return record('textKeySet', r);
      },
    },
  };
}

export function createCarsDouble() {
  const known = new Map([['car_compact', 'Compact'], ['car_sport', 'Sport']]);
  const specs = new Map([
    ['car_compact', {
      carId: 'car_compact', name: 'Compact', price: 10000, sellPrice: 2500, year: 1995,
      countryCode: 'JP', makerLabel: 'maker', tunerLabel: 'maker', category: 0,
      powerPs: 120, torque: '15.0', massKg: 1050, lengthMm: 3850, widthMm: 1690, heightMm: 1380,
      drivetrain: 'FF', displacement: '1595',
    }],
    ['car_sport', {
      carId: 'car_sport', name: 'Sport', price: 11000, sellPrice: 2750, year: 1995,
      countryCode: 'JP', makerLabel: 'maker', tunerLabel: 'maker', category: 0,
      powerPs: 160, torque: '15.0', massKg: 1150, lengthMm: 4050, widthMm: 1690, heightMm: 1380,
      drivetrain: 'FR', displacement: '1595',
    }],
  ]);
  const garage = ['car_compact'];
  let current = 'car_compact';
  const calls = [];
  const err = (code, message) => ({ ok: false, code, message });
  const record = (op, r) => { calls.push({ op, ok: r.ok, ...(r.ok ? {} : { code: r.code }) }); return r; };
  const checkId = (carId) => typeof carId === 'string' && CAR_RE.test(carId) ? null : err('invalid_car_id', 'invalid carId: ' + String(carId));
  return {
    calls,
    module: {
      garageCars() {
        const r = { ok: true, value: { carIds: [...garage], count: garage.length } };
        return record('garageCars', r);
      },
      currentCar() {
        const r = { ok: true, value: { carId: current, name: known.get(current) || '' } };
        return record('currentCar', r);
      },
      selectCar(carId) {
        let r = checkId(carId);
        if (!r && !known.has(carId)) r = err('unknown_car', 'unknown car: ' + carId);
        if (!r && !garage.includes(carId)) r = err('car_not_in_garage', 'car not in garage: ' + carId);
        if (!r) { current = carId; r = { ok: true, value: null }; }
        return record('selectCar', r);
      },
      addGarageCar(carId) {
        let r = checkId(carId);
        if (!r && !known.has(carId)) r = err('unknown_car', 'unknown car: ' + carId);
        if (!r && garage.includes(carId)) r = err('car_already_in_garage', 'car already in garage: ' + carId);
        if (!r && garage.length >= 4) r = err('garage_full', 'garage is full');
        if (!r) { garage.push(carId); r = { ok: true, value: null }; }
        return record('addGarageCar', r);
      },
      removeGarageCar(carId) {
        let r = checkId(carId);
        if (!r && !garage.includes(carId)) r = err('car_not_in_garage', 'car not in garage: ' + carId);
        if (!r) {
          const idx = garage.indexOf(carId);
          garage.splice(idx, 1);
          if (current === carId) current = '';
          r = { ok: true, value: null };
        }
        return record('removeGarageCar', r);
      },
      carSpec(carId) {
        let r = checkId(carId);
        if (!r && !specs.has(carId)) r = err('unknown_car', 'unknown car: ' + carId);
        if (!r) r = { ok: true, value: { ...specs.get(carId) } };
        return record('carSpec', r);
      },
      carPrice(carId) {
        let r = checkId(carId);
        if (!r && !specs.has(carId)) r = err('unknown_car', 'unknown car: ' + carId);
        if (!r) r = { ok: true, value: specs.get(carId).price };
        return record('carPrice', r);
      },
    },
  };
}

export function createGameplayDouble() {
  const state = {
    phase: 'racing', lapLimit: 3, timeLimitSeconds: 0, aiDifficulty: 'normal',
    telemetry: { phase: 'racing', speedKph: 0, lap: 1, totalLaps: 3, position: 1, fieldSize: 8, gapAheadSeconds: 0, gapBehindSeconds: 0 },
    assists: { abs: true, tcs: true, asm: false, steeringAssist: false },
    opponents: [],
    launched: null,
  };
  // The few cars and courses of the game this double knows; the limits are those of
  // runtime/mod/gtts/gameplay.ts.
  const cars = new Set(['ac_427_sc_66', 's2000_99', 'viper_gts_99', '_500_f_65', '_787b_91']);
  const courses = new Set(['autumn_ps2', 'r_autumn_ps2', 'suzuka_east_ps2', 'montecarlo_ps2', 'grandcanyon_ps2']);
  // Some cars never go on dirt.
  const roadCars = new Set(['ac_427_sc_66', '_787b_91']);
  const canRun = (car, course) => !roadCars.has(car) || course !== 'grandcanyon_ps2';
  const calls = [];
  const err = (code, message) => ({ ok: false, code, message });
  const record = (op, r) => { calls.push({ op, ok: r.ok, ...(r.ok ? {} : { code: r.code }) }); return r; };
  const isObject = (value) => value !== null && typeof value === 'object' && !Array.isArray(value);
  const within = (value, low, high) => Number.isInteger(value) && value >= low && value <= high;
  const given = (value) => value !== undefined && value !== null;
  // Each answers the error of a bad argument, or null.
  function badAssists(settings) {
    if (!isObject(settings)) return err('invalid_assists', 'assists must be an object');
    if (given(settings.tcs) && !within(settings.tcs, 0, 10)) return err('invalid_assists', 'tcs must be a whole number from 0 to 10');
    if (given(settings.asm) && typeof settings.asm !== 'boolean') return err('invalid_assists', 'asm must be true or false');
    if (given(settings.steeringAssist) && !within(settings.steeringAssist, 0, 2)) return err('invalid_assists', 'steeringAssist must be a whole number from 0 to 2');
    return null;
  }
  function badOpponents(list) {
    if (!Array.isArray(list) || list.length > 3) return err('invalid_opponent', 'opponents must be a list of at most 3');
    for (const entry of list) {
      if (!isObject(entry)) return err('invalid_opponent', 'an opponent must be an object');
      if (!cars.has(entry.carId)) return err('invalid_opponent', "an opponent's carId is not a car of the game");
      if (!within(entry.aiSkill, 0, 100)) return err('invalid_opponent', 'aiSkill must be a whole number from 0 to 100');
      if (given(entry.startDelaySeconds) && !within(entry.startDelaySeconds, 0, 120)) return err('invalid_opponent', 'startDelaySeconds must be a whole number from 0 to 120');
    }
    return null;
  }
  function badRace(spec) {
    if (state.launched) return err('race_in_progress', 'a race is starting or running');
    if (!isObject(spec)) return err('invalid_race', 'the race must be an object');
    if (!courses.has(spec.courseId)) return err('invalid_course', 'courseId is not a course of the game');
    if (!within(spec.laps, 1, 99)) return err('invalid_laps', 'laps must be a whole number from 1 to 99');
    if (given(spec.timeLimitSeconds) && !within(spec.timeLimitSeconds, 0, 3600)) return err('invalid_time_limit', 'timeLimitSeconds must be a whole number from 0 to 3600');
    if (given(spec.startType) && spec.startType !== 'grid' && spec.startType !== 'rolling') return err('invalid_start_type', 'startType must be grid or rolling');
    if (given(spec.playerStartDelaySeconds) && !within(spec.playerStartDelaySeconds, 0, 120)) return err('invalid_start_type', 'playerStartDelaySeconds must be a whole number from 0 to 120');
    const bad = (given(spec.assists) ? badAssists(spec.assists) : null) || badOpponents(spec.opponents);
    if (bad) return bad;
    if (!spec.opponents.every((entry) => canRun(entry.carId, spec.courseId))) return err('invalid_opponent', "an opponent's car cannot drive on this course");
    if (given(spec.prizes)) {
      if (!Array.isArray(spec.prizes) || spec.prizes.length > 4) return err('invalid_prize', 'prizes must be a list of at most 4');
      if (!spec.prizes.every((prize) => within(prize, 0, 99000000))) return err('invalid_prize', 'a prize must be a whole number from 0 to 99000000');
    }
    if (given(spec.playerCarId) && !cars.has(spec.playerCarId)) return err('invalid_car', 'playerCarId is not a car of the game');
    if (given(spec.playerCarId) && !canRun(spec.playerCarId, spec.courseId)) return err('invalid_car', 'the lent car cannot drive on this course');
    return null;
  }
  const copies = (list) => list.map((entry) => ({ carId: entry.carId, aiSkill: entry.aiSkill, startDelaySeconds: entry.startDelaySeconds ?? 0 }));
  const done = { ok: true, value: null };
  return {
    calls,
    module: {
      racePhase() { return record('racePhase', { ok: true, value: state.phase }); },
      rules() {
        return record('rules', {
          ok: true,
          value: { lapLimit: state.lapLimit, timeLimitSeconds: state.timeLimitSeconds, aiDifficulty: state.aiDifficulty },
        });
      },
      setLapLimit(laps) {
        let r;
        if (!Number.isInteger(laps) || laps < 1 || laps > 99) r = err('invalid_laps', 'invalid laps: ' + String(laps));
        else { state.lapLimit = laps; r = { ok: true, value: null }; }
        return record('setLapLimit', r);
      },
      setTimeLimit(seconds) {
        let r;
        if (!Number.isInteger(seconds) || seconds < 0 || seconds > 3600) r = err('invalid_time_limit', 'invalid time limit: ' + String(seconds));
        else { state.timeLimitSeconds = seconds; r = { ok: true, value: null }; }
        return record('setTimeLimit', r);
      },
      setAiDifficulty(level) {
        let r;
        if (level !== 'easy' && level !== 'normal' && level !== 'hard') r = err('invalid_difficulty', 'invalid difficulty: ' + String(level));
        else { state.aiDifficulty = level; r = { ok: true, value: null }; }
        return record('setAiDifficulty', r);
      },
      telemetry() {
        return record('telemetry', { ok: true, value: { ...state.telemetry } });
      },
      assists() {
        return record('assists', { ok: true, value: { ...state.assists } });
      },
      setAssists(settings) {
        return record('setAssists', badAssists(settings) || done);
      },
      setOpponents(roster) {
        const bad = badOpponents(roster) || (roster.length === 0 ? err('invalid_opponent', 'opponents must be a list of 1 to 3') : null);
        if (!bad) state.opponents = copies(roster);
        return record('setOpponents', bad || done);
      },
      opponents() {
        return record('opponents', { ok: true, value: copies(state.opponents) });
      },
      clearOpponents() {
        state.opponents = [];
        return record('clearOpponents', done);
      },
      launchRace(spec) {
        const bad = badRace(spec);
        if (!bad) state.launched = spec;
        return record('launchRace', bad || done);
      },
    },
  };
}

export function createCareerDouble() {
  const licences = new Map([['a', 'bronze'], ['b', 'silver']]);
  const calendar = new Map([['event_1', 'available'], ['event_2', 'completed']]);
  const championships = new Map();
  const state = { credits: 5000 };
  const calls = [];
  const err = (code, message) => ({ ok: false, code, message });
  const record = (op, r) => { calls.push({ op, ok: r.ok, ...(r.ok ? {} : { code: r.code }) }); return r; };
  const validCredits = (n) => Number.isInteger(n) && n >= 0 && n <= 999999999;
  const validId = (s) => typeof s === 'string' && /^[A-Za-z0-9_.:-]{1,64}$/.test(s);
  const validText = (s) => typeof s === 'string' && s.trim().length > 0 && s.length <= 128;
  const validRank = (r) => ['none', 'bronze', 'silver', 'gold'].includes(r);
  function validateChampionship(spec) {
    if (!spec || typeof spec !== 'object' || !validId(spec.id) || !validText(spec.title)) return err('invalid_championship', 'invalid championship id or title');
    if (!Array.isArray(spec.rounds) || spec.rounds.length < 1 || spec.rounds.length > 16) return err('invalid_championship', 'championship must have 1 to 16 rounds');
    if (!Array.isArray(spec.points) || spec.points.length < 1 || spec.points.length > 32) return err('invalid_championship', 'points table must have 1 to 32 positions');
    for (const p of spec.points) if (!Number.isInteger(p) || p < 0 || p > 100000) return err('invalid_championship', 'points must be 0..100000');
    if (spec.unlockId !== '' && !validId(spec.unlockId)) return err('invalid_championship', 'invalid unlock id: ' + String(spec.unlockId));
    const ids = new Set();
    for (const round of spec.rounds) {
      if (!round || typeof round !== 'object' || !validId(round.id) || ids.has(round.id)) return err('invalid_round', 'invalid or duplicate round id');
      ids.add(round.id);
      if (!validText(round.name) || !validId(round.courseId)) return err('invalid_round', 'invalid round name or course');
      if (!Number.isInteger(round.laps) || round.laps < 1 || round.laps > 99) return err('invalid_round', 'round laps out of range');
      if (!validCredits(round.entryFee) || !validCredits(round.prize)) return err('invalid_round', 'round fees/prizes out of range');
      if (!validRank(round.minLicence)) return err('invalid_round', 'invalid round licence');
    }
    return null;
  }
  function findRound(champ, roundId) {
    return champ.spec.rounds.find((r) => r.id === roundId) || null;
  }
  function sortedStandings(champ) {
    return [...champ.standings.values()].sort((a, b) => b.points - a.points || (a.entrantId < b.entrantId ? -1 : a.entrantId > b.entrantId ? 1 : 0));
  }
  return {
    calls,
    module: {
      credits() { return record('credits', { ok: true, value: state.credits }); },
      day() { return record('day', { ok: true, value: 1 }); },
      addCar(carId) {
        // The game also refuses a car its catalogue does not hold (unknown_car).
        const r = typeof carId === 'string' && CAR_RE.test(carId)
          ? { ok: true, value: 0 } : err('invalid_car_id', 'invalid carId: ' + String(carId));
        return record('addCar', r);
      },
      addCredits(delta) {
        let r;
        const next = state.credits + delta;
        if (!Number.isInteger(delta) || !validCredits(next)) r = err('invalid_credits', 'invalid credit delta: ' + String(delta));
        else { state.credits = next; r = { ok: true, value: next }; }
        return record('addCredits', r);
      },
      setCredits(amount) {
        let r;
        if (!validCredits(amount)) r = err('invalid_credits', 'invalid credits: ' + String(amount));
        else { state.credits = amount; r = { ok: true, value: null }; }
        return record('setCredits', r);
      },
      licenceRank(licenceId) {
        let r;
        if (!LICENCE_RE.test(licenceId || '')) r = err('invalid_licence', 'invalid licenceId: ' + String(licenceId));
        else if (!licences.has(licenceId)) r = err('unknown_licence', 'unknown licence: ' + licenceId);
        else r = { ok: true, value: licences.get(licenceId) };
        return record('licenceRank', r);
      },
      calendarStatus(eventId) {
        let r;
        if (!EVENT_RE.test(eventId || '')) r = err('invalid_event', 'invalid eventId: ' + String(eventId));
        else if (!calendar.has(eventId)) r = err('unknown_event', 'unknown event: ' + eventId);
        else r = { ok: true, value: calendar.get(eventId) };
        return record('calendarStatus', r);
      },
      defineChampionship(spec) {
        let r = validateChampionship(spec);
        if (!r && championships.has(spec.id)) r = err('duplicate_championship', 'championship already defined: ' + spec.id);
        if (!r) {
          championships.set(spec.id, { spec: JSON.parse(JSON.stringify(spec)), recorded: new Set(), claimed: new Set(), standings: new Map() });
          r = { ok: true, value: null };
        }
        return record('defineChampionship', r);
      },
      championshipRounds(championshipId) {
        let r;
        if (!validId(championshipId)) r = err('invalid_championship', 'invalid championshipId: ' + String(championshipId));
        else if (!championships.has(championshipId)) r = err('unknown_championship', 'unknown championship: ' + championshipId);
        else r = { ok: true, value: JSON.parse(JSON.stringify(championships.get(championshipId).spec.rounds)) };
        return record('championshipRounds', r);
      },
      recordRoundResult(championshipId, roundId, entrantId, position) {
        let r;
        if (!validId(championshipId)) r = err('invalid_championship', 'invalid championshipId: ' + String(championshipId));
        else if (!championships.has(championshipId)) r = err('unknown_championship', 'unknown championship: ' + championshipId);
        else {
          const champ = championships.get(championshipId);
          const round = findRound(champ, roundId);
          if (!round) r = err('unknown_round', 'unknown round: ' + String(roundId));
          else if (!validId(entrantId)) r = err('invalid_entrant', 'invalid entrantId: ' + String(entrantId));
          else if (!Number.isInteger(position) || position < 1 || position > 64) r = err('invalid_position', 'position must be 1..64');
          else {
            const awarded = position <= champ.spec.points.length ? champ.spec.points[position - 1] : 0;
            let entry = champ.standings.get(entrantId);
            if (!entry) { entry = { entrantId, points: 0, roundsCompleted: 0, wins: 0 }; champ.standings.set(entrantId, entry); }
            entry.points += awarded;
            entry.roundsCompleted += 1;
            if (position === 1) entry.wins += 1;
            champ.recorded.add(roundId);
            r = { ok: true, value: awarded };
          }
        }
        return record('recordRoundResult', r);
      },
      championshipStandings(championshipId) {
        let r;
        if (!validId(championshipId)) r = err('invalid_championship', 'invalid championshipId: ' + String(championshipId));
        else if (!championships.has(championshipId)) r = err('unknown_championship', 'unknown championship: ' + championshipId);
        else r = { ok: true, value: sortedStandings(championships.get(championshipId)).map((e) => ({ ...e })) };
        return record('championshipStandings', r);
      },
      claimPrize(championshipId, roundId) {
        let r;
        if (!validId(championshipId)) r = err('invalid_championship', 'invalid championshipId: ' + String(championshipId));
        else if (!championships.has(championshipId)) r = err('unknown_championship', 'unknown championship: ' + championshipId);
        else {
          const champ = championships.get(championshipId);
          const round = findRound(champ, roundId);
          if (!round) r = err('unknown_round', 'unknown round: ' + String(roundId));
          else if (!champ.recorded.has(roundId)) r = err('prize_not_available', 'round has no recorded result: ' + roundId);
          else if (champ.claimed.has(roundId)) r = err('prize_already_claimed', 'prize already claimed for round: ' + roundId);
          else if (!validCredits(state.credits + round.prize)) r = err('invalid_credits', 'credit balance out of range');
          else {
            state.credits += round.prize;
            champ.claimed.add(roundId);
            r = { ok: true, value: round.prize };
          }
        }
        return record('claimPrize', r);
      },
      championshipUnlocks(championshipId) {
        let r;
        if (!validId(championshipId)) r = err('invalid_championship', 'invalid championshipId: ' + String(championshipId));
        else if (!championships.has(championshipId)) r = err('unknown_championship', 'unknown championship: ' + championshipId);
        else {
          const champ = championships.get(championshipId);
          const all = champ.spec.unlockId !== '' && champ.spec.rounds.length > 0 && champ.spec.rounds.every((rd) => champ.recorded.has(rd.id));
          r = { ok: true, value: all ? [champ.spec.unlockId] : [] };
        }
        return record('championshipUnlocks', r);
      },
    },
  };
}

const UI_MAX_ID = 32;
const UI_MAX_TEXT = 256;
const UI_BUTTONS = ['up', 'down', 'left', 'right', 'cross', 'circle', 'square', 'triangle', 'start', 'select', 'l', 'r'];

// `pictures`: the names of the pictures the mod ships.
export function createUiDouble({ pictures = ['trophy'] } = {}) {
  const calls = [];
  const err = (code, message) => ({ ok: false, code, message });
  const ok = (value) => ({ ok: true, value });
  const record = (res, op, ...extra) => {
    calls.push({ op, extra, ok: res.ok, code: res.ok ? undefined : res.code });
    return res;
  };

  function validId(id) {
    return typeof id === 'string' && id.length >= 1 && id.length <= UI_MAX_ID && /^[a-z0-9][a-z0-9_.-]*$/.test(id);
  }
  function checkId(field, id) {
    return validId(id) ? null : err('invalid_id', field + ' must match [a-z0-9][a-z0-9_.-]{0,31}');
  }
  function checkText(field, text) {
    if (typeof text !== 'string' || text.trim().length === 0) return err('invalid_message', field + ' must not be empty');
    if (text.length > UI_MAX_TEXT) return err('text_too_long', field + ' must be at most 256 characters');
    return null;
  }
  function validPageTarget(page, target) {
    if (typeof target !== 'string' || !target.startsWith('line:')) return false;
    const digits = target.slice(5);
    if (!/^\d+$/.test(digits)) return false;
    return Number(digits) < page.lines.length;
  }

  const hud = [];
  const notifications = [];
  const messages = [];
  const dialogs = [];
  let nextDialog = 1;
  const pages = new Map();
  const menus = new Map();
  const lists = new Map();
  const actions = [];
  let nextAction = 1;
  const drawn = [];
  const state = { inMenu: true };  // set to false for a call outside of a menu's handler
  const tiles = [];

  function invokeActions(kind, containerId, itemId, index) {
    for (const entry of [...actions]) {
      if (entry.kind !== kind || entry.containerId !== containerId) continue;
      const result = typeof entry.handler === 'function'
        ? entry.handler({ kind, containerId, itemId, index })
        : err('invalid_handler', 'handler was cleared');
      if (!result || result.ok !== true) {
        calls.push({ op: 'actionError', ok: false, code: result && result.code ? result.code : 'handler_error' });
      }
    }
  }
  function registerAction(kind, containerId, handler, op) {
    const res = (() => {
      const bad = checkId('containerId', containerId);
      if (bad) return bad;
      if (typeof handler !== 'function') return err('invalid_handler', 'handler must be callable');
      const id = nextAction++;
      actions.push({ id, kind, containerId, handler });
      return ok(id);
    })();
    return record(res, op, containerId);
  }

  function findPage(id) { return pages.get(id) || null; }
  function findMenu(id) { return menus.get(id) || null; }
  function findList(id) { return lists.get(id) || null; }

  function setHudText(id, text) {
    const res = (() => {
      const bad = checkId('id', id) || checkText('text', text);
      if (bad) return bad;
      const slot = hud.find((s) => s.id === id);
      if (slot) slot.text = text;
      else hud.push({ id, text });
      return ok(null);
    })();
    return record(res, 'setHudText', id, text);
  }
  function clearHudText(id) {
    const res = (() => {
      const bad = checkId('id', id);
      if (bad) return bad;
      const index = hud.findIndex((s) => s.id === id);
      if (index < 0) return err('unknown_hud', 'unknown HUD slot: ' + id);
      hud.splice(index, 1);
      return ok(null);
    })();
    return record(res, 'clearHudText', id);
  }
  function notify(message) {
    const res = (() => {
      // The game counts the bytes of the text. It also refuses outside the main menu (unavailable).
      if (typeof message !== 'string' || /^ *$/.test(message)) return err('invalid_message', 'notify takes a text of 1 to 256 characters');
      if (Buffer.byteLength(message) > UI_MAX_TEXT) return err('text_too_long', 'notify takes a text of 1 to 256 characters');
      notifications.push(message);
      return ok(null);
    })();
    return record(res, 'notify', message);
  }
  function showMessage(title, message) {
    const res = (() => {
      const bad = checkText('title', title) || checkText('message', message);
      if (bad) return bad;
      messages.push({ title, message });
      return ok(null);
    })();
    return record(res, 'showMessage', title, message);
  }
  function confirm(title, message, confirmLabel, cancelLabel) {
    const res = (() => {
      const bad = checkText('title', title) || checkText('message', message) ||
        checkText('confirmLabel', confirmLabel) || checkText('cancelLabel', cancelLabel);
      if (bad) return bad;
      let pending = 0;
      for (const d of dialogs) if (d.status === 'pending') pending++;
      if (pending >= 4) return err('dialog_limit', 'at most 4 dialogs may be pending');
      const id = 'dialog-' + (nextDialog++);
      dialogs.push({ id, status: 'pending' });
      return ok(id);
    })();
    return record(res, 'confirm', title, message);
  }
  function dialogResult(dialogId) {
    const res = (() => {
      const bad = checkId('dialogId', dialogId);
      if (bad) return bad;
      const dialog = dialogs.find((d) => d.id === dialogId);
      if (!dialog) return err('unknown_dialog', 'unknown dialog: ' + dialogId);
      return ok({ id: dialog.id, status: dialog.status });
    })();
    return record(res, 'dialogResult', dialogId);
  }
  function closeDialog(dialogId) {
    const res = (() => {
      const bad = checkId('dialogId', dialogId);
      if (bad) return bad;
      const dialog = dialogs.find((d) => d.id === dialogId);
      if (!dialog) return err('unknown_dialog', 'unknown dialog: ' + dialogId);
      if (dialog.status === 'pending') dialog.status = 'cancelled';
      return ok(null);
    })();
    return record(res, 'closeDialog', dialogId);
  }
  function definePage(spec) {
    const res = (() => {
      if (!spec || typeof spec !== 'object') return err('invalid_page', 'page spec must be an object');
      const bad = checkId('page id', spec.id);
      if (bad) return bad;
      const badTitle = checkText('page title', spec.title);
      if (badTitle) return badTitle;
      if (!Array.isArray(spec.lines) || spec.lines.length < 1 || spec.lines.length > 16) {
        return err('invalid_page', 'page must have 1 to 16 lines');
      }
      for (const line of spec.lines) {
        const badLine = checkText('page line', line);
        if (badLine) return badLine;
      }
      if (findPage(spec.id) || findMenu(spec.id)) return err('duplicate_page', 'id already defined: ' + spec.id);
      pages.set(spec.id, {
        id: spec.id,
        title: spec.title,
        lines: [...spec.lines],
        open: false,
        focus: null,
      });
      return ok(null);
    })();
    return record(res, 'definePage', spec && spec.id);
  }
  function showPage(id) {
    const res = (() => {
      const bad = checkId('id', id);
      if (bad) return bad;
      const page = findPage(id);
      if (!page) return err('unknown_page', 'unknown page: ' + id);
      if (!page.open) { page.open = true; page.focus = null; }
      return ok(null);
    })();
    return record(res, 'showPage', id);
  }
  function hidePage(id) {
    const res = (() => {
      const bad = checkId('id', id);
      if (bad) return bad;
      const page = findPage(id);
      if (!page) return err('unknown_page', 'unknown page: ' + id);
      if (!page.open) return err('page_not_open', 'page is not open: ' + id);
      page.open = false;
      page.focus = null;
      return ok(null);
    })();
    return record(res, 'hidePage', id);
  }
  function defineMenu(spec) {
    const res = (() => {
      if (!spec || typeof spec !== 'object') return err('invalid_menu', 'menu spec must be an object');
      const bad = checkId('menu id', spec.id);
      if (bad) return bad;
      const badTitle = checkText('menu title', spec.title);
      if (badTitle) return badTitle;
      if (!Array.isArray(spec.items) || spec.items.length < 1 || spec.items.length > 32) {
        return err('invalid_menu', 'menu must have 1 to 32 items');
      }
      const seen = new Set();
      for (const item of spec.items) {
        if (!item || typeof item !== 'object') return err('invalid_menu', 'menu item must be an object');
        const badId = checkId('menu item id', item.id);
        if (badId) return badId;
        const badLabel = checkText('menu item label', item.label);
        if (badLabel) return badLabel;
        if (seen.has(item.id)) return err('invalid_menu', 'duplicate menu item id: ' + item.id);
        seen.add(item.id);
      }
      if (findPage(spec.id) || findMenu(spec.id)) return err('duplicate_menu', 'id already defined: ' + spec.id);
      menus.set(spec.id, {
        id: spec.id,
        title: spec.title,
        items: spec.items.map((i) => ({ id: i.id, label: i.label, enabled: i.enabled !== false })),
        open: false,
        selected: 0,
        chosen: null,
        focus: null,
      });
      return ok(null);
    })();
    return record(res, 'defineMenu', spec && spec.id);
  }
  function showMenu(id) {
    const res = (() => {
      const bad = checkId('id', id);
      if (bad) return bad;
      const menu = findMenu(id);
      if (!menu) return err('unknown_menu', 'unknown menu: ' + id);
      if (!menu.open) { menu.open = true; menu.selected = 0; menu.chosen = null; menu.focus = null; }
      return ok(null);
    })();
    return record(res, 'showMenu', id);
  }
  function hideMenu(id) {
    const res = (() => {
      const bad = checkId('id', id);
      if (bad) return bad;
      const menu = findMenu(id);
      if (!menu) return err('unknown_menu', 'unknown menu: ' + id);
      if (!menu.open) return err('menu_not_open', 'menu is not open: ' + id);
      menu.open = false;
      menu.focus = null;
      return ok(null);
    })();
    return record(res, 'hideMenu', id);
  }
  function menuState(id) {
    const res = (() => {
      const bad = checkId('id', id);
      if (bad) return bad;
      const menu = findMenu(id);
      if (!menu) return err('unknown_menu', 'unknown menu: ' + id);
      return ok({
        id: menu.id,
        title: menu.title,
        open: menu.open,
        items: menu.items.map((i) => ({ id: i.id, label: i.label, enabled: i.enabled })),
        selected: menu.selected,
        chosen: menu.chosen,
      });
    })();
    return record(res, 'menuState', id);
  }
  function selectMenuItem(id, index) {
    const res = (() => {
      const bad = checkId('id', id);
      if (bad) return bad;
      const menu = findMenu(id);
      if (!menu) return err('unknown_menu', 'unknown menu: ' + id);
      if (!menu.open) return err('menu_not_open', 'menu is not open: ' + id);
      if (!Number.isInteger(index) || index < 0 || index >= menu.items.length) {
        return err('index_out_of_range', 'menu index out of range: ' + String(index));
      }
      if (!menu.items[index].enabled) {
        return err('item_disabled', 'menu item is disabled: ' + menu.items[index].id);
      }
      const previous = menu.selected;
      menu.selected = index;
      menu.chosen = menu.items[index].id;
      if (previous !== index) invokeActions('change', menu.id, menu.items[index].id, index);
      invokeActions('select', menu.id, menu.items[index].id, index);
      return ok(null);
    })();
    return record(res, 'selectMenuItem', id, index);
  }
  function setFocus(containerId, targetId) {
    const res = (() => {
      const bad = checkId('containerId', containerId);
      if (bad) return bad;
      const page = findPage(containerId);
      if (page) {
        if (!page.open) return err('page_not_open', 'page is not open: ' + containerId);
        if (!validPageTarget(page, targetId)) return err('unknown_target', 'unknown page target: ' + String(targetId));
        page.focus = targetId;
        return ok(null);
      }
      const menu = findMenu(containerId);
      if (menu) {
        if (!menu.open) return err('menu_not_open', 'menu is not open: ' + containerId);
        if (!menu.items.some((i) => i.id === targetId)) return err('unknown_target', 'unknown menu target: ' + String(targetId));
        menu.focus = targetId;
        return ok(null);
      }
      return err('unknown_container', 'unknown container: ' + containerId);
    })();
    return record(res, 'setFocus', containerId, targetId);
  }
  function focused(containerId) {
    const res = (() => {
      const bad = checkId('containerId', containerId);
      if (bad) return bad;
      const page = findPage(containerId);
      if (page) return ok(page.focus);
      const menu = findMenu(containerId);
      if (menu) return ok(menu.focus);
      return err('unknown_container', 'unknown container: ' + containerId);
    })();
    return record(res, 'focused', containerId);
  }
  function isButtonPressed(button) {
    const res = (typeof button === 'string' && UI_BUTTONS.includes(button))
      ? ok(false)
      : err('unknown_button', 'unknown button: ' + String(button));
    return record(res, 'isButtonPressed', button);
  }
  function isButtonHeld(button) {
    const res = (typeof button === 'string' && UI_BUTTONS.includes(button))
      ? ok(false)
      : err('unknown_button', 'unknown button: ' + String(button));
    return record(res, 'isButtonHeld', button);
  }
  function setListItems(listId, items) {
    const res = (() => {
      const bad = checkId('listId', listId);
      if (bad) return bad;
      if (!Array.isArray(items) || items.length < 1 || items.length > 32) {
        return err('invalid_list', 'list must have 1 to 32 items');
      }
      const seen = new Set();
      const copy = [];
      for (const item of items) {
        if (!item || typeof item !== 'object') return err('invalid_list', 'list item must be an object');
        const badId = checkId('list item id', item.id);
        if (badId) return badId;
        const badLabel = checkText('list item label', item.label);
        if (badLabel) return badLabel;
        if (seen.has(item.id)) return err('invalid_list', 'duplicate list item id: ' + item.id);
        seen.add(item.id);
        copy.push({ id: item.id, label: item.label });
      }
      let list = findList(listId);
      if (list) {
        list.items = copy;
        if (list.selected >= copy.length) list.selected = 0;
      } else {
        list = { id: listId, items: copy, selected: 0 };
        lists.set(listId, list);
      }
      return ok(null);
    })();
    return record(res, 'setListItems', listId);
  }
  function selectListItem(listId, index) {
    const res = (() => {
      const bad = checkId('listId', listId);
      if (bad) return bad;
      const list = findList(listId);
      if (!list) return err('unknown_list', 'unknown list: ' + listId);
      if (!Number.isInteger(index) || index < 0 || index >= list.items.length) {
        return err('index_out_of_range', 'list index out of range: ' + String(index));
      }
      const previous = list.selected;
      list.selected = index;
      if (previous !== index) invokeActions('change', list.id, list.items[index].id, index);
      invokeActions('select', list.id, list.items[index].id, index);
      return ok(null);
    })();
    return record(res, 'selectListItem', listId, index);
  }
  function selectedListItem(listId) {
    const res = (() => {
      const bad = checkId('listId', listId);
      if (bad) return bad;
      const list = findList(listId);
      if (!list) return err('unknown_list', 'unknown list: ' + listId);
      return ok(list.selected);
    })();
    return record(res, 'selectedListItem', listId);
  }
  function onSelect(containerId, handler) { return registerAction('select', containerId, handler, 'onSelect'); }
  function onChange(containerId, handler) { return registerAction('change', containerId, handler, 'onChange'); }
  function onBack(containerId, handler) { return registerAction('back', containerId, handler, 'onBack'); }
  function back(containerId) {
    const res = (() => {
      const bad = checkId('containerId', containerId);
      if (bad) return bad;
      const page = findPage(containerId);
      if (page) {
        if (!page.open) return err('page_not_open', 'page is not open: ' + containerId);
        invokeActions('back', page.id, '', 0);
        return ok(null);
      }
      const menu = findMenu(containerId);
      if (menu) {
        if (!menu.open) return err('menu_not_open', 'menu is not open: ' + containerId);
        invokeActions('back', menu.id, '', 0);
        return ok(null);
      }
      return err('unknown_container', 'unknown container: ' + containerId);
    })();
    return record(res, 'back', containerId);
  }

  // The live script takes a literal, not an object of a mod's own class.
  const isMap = (value) => value !== null && typeof value === 'object' && Object.getPrototypeOf(value) === Object.prototype;
  const known = (picture) => pictures.includes(picture) ? null : err('unknown_picture', 'the mod has no picture ' + picture);

  function drawPicture(placement) {
    const res = (() => {
      if (!isMap(placement) || typeof placement.id !== 'string' || typeof placement.picture !== 'string') {
        return err('invalid_id', 'id and picture must be texts');
      }
      const { id, picture, x, y, width, height } = placement;
      if (![x, y, width, height].every(Number.isInteger)) return err('invalid_placement', 'x, y, width and height must be int');
      const badId = checkId('id', id) || checkId('picture', picture);
      if (badId) return badId;
      if (x < 0 || y < 0 || width < 1 || height < 1 || x + width > 480 || y + height > 272) {
        return err('invalid_placement', 'a picture must lie inside the screen of 480x272');
      }
      const missing = known(picture);
      if (missing) return missing;
      if (!state.inMenu) return err('not_in_menu', 'pictures can be drawn while a menu_open or tile_press handler runs, outside of races');
      const at = drawn.findIndex((p) => p.id === id);
      const others = drawn.filter((p) => p.id !== id);
      const large = (p) => p.width > 240 || p.height > 136;
      if (others.length >= 8 || (large({ width, height }) && others.some(large))) {
        return err('picture_limit', 'at most 8 pictures per mod on a page, one of them larger than 240x136');
      }
      drawn.splice(at < 0 ? drawn.length : at, 1, { id, picture, x, y, width, height });
      return ok(null);
    })();
    return record(res, 'drawPicture', placement && placement.id);
  }

  function clearPicture(id) {
    const res = (() => {
      const badId = checkId('id', id);
      if (badId) return badId;
      const at = drawn.findIndex((p) => p.id === id);
      if (at < 0) return err('unknown_drawing', 'no picture is drawn as ' + id);
      drawn.splice(at, 1);
      return ok(null);
    })();
    return record(res, 'clearPicture', id);
  }

  function registerMenuTile(spec) {
    const res = (() => {
      if (!isMap(spec) || ![spec.id, spec.title, spec.picture].every((t) => typeof t === 'string')) {
        return err('invalid_tile', 'id, title and picture must be texts');
      }
      const { id, title, picture } = spec;
      const subtitle = spec.subtitle ?? '';
      if (typeof subtitle !== 'string') return err('invalid_tile', 'subtitle must be a text');
      const badId = checkId('tile id', id);
      if (badId) return badId;
      if (title.trim() === '') return err('invalid_message', 'tile title must not be empty');
      if (Buffer.byteLength(title) > 32 || Buffer.byteLength(subtitle) > 40) {
        return err('text_too_long', "a tile's title has at most 32 bytes and its subtitle 40");
      }
      const missing = checkId('picture', picture) || known(picture);
      if (missing) return missing;
      if (tiles.some((t) => t.id === id)) return err('duplicate_tile', 'tile already registered: ' + id);
      if (tiles.length >= 8) return err('tile_limit', 'at most 8 tiles per mod');
      tiles.push({ id, title, subtitle, picture });
      return ok(null);
    })();
    return record(res, 'registerMenuTile', spec && spec.id);
  }

  function removeMenuTile(id) {
    const res = (() => {
      const badId = checkId('id', id);
      if (badId) return badId;
      const idx = tiles.findIndex((t) => t.id === id);
      if (idx < 0) return err('unknown_tile', 'unknown tile: ' + id);
      tiles.splice(idx, 1);
      return ok(null);
    })();
    return record(res, 'removeMenuTile', id);
  }

  function menuTiles() {
    return record(ok(tiles.map((t) => ({ ...t }))), 'menuTiles');
  }

  return {
    calls,
    state,
    module: {
      setHudText,
      clearHudText,
      notify,
      showMessage,
      confirm,
      dialogResult,
      closeDialog,
      definePage,
      showPage,
      hidePage,
      defineMenu,
      showMenu,
      hideMenu,
      menuState,
      selectMenuItem,
      setFocus,
      focused,
      isButtonPressed,
      isButtonHeld,
      setListItems,
      selectListItem,
      selectedListItem,
      onSelect,
      onChange,
      onBack,
      back,
      drawPicture,
      clearPicture,
      registerMenuTile,
      removeMenuTile,
      menuTiles,
    },
  };
}

const DEVTOOLS_LEVELS = ['debug', 'info', 'warn', 'error'];
const DEVTOOLS_MAX_TEXT = 1024;

const DEVTOOLS_MAX_ENTRIES = 256;
const DEVTOOLS_MAX_RETAINED_BYTES = 256 * 1024;

export function createDevtoolsDouble() {
  const calls = [];
  const logs = [];
  const marks = [];
  const failures = [];
  let retainedBytes = 0;
  let droppedLogs = 0;
  let droppedMarks = 0;
  let droppedFailures = 0;
  let droppedCalls = 0;
  const err = (code, message) => ({ ok: false, code, message });
  const ok = (value) => ({ ok: true, value });
  function evict() {
    while (logs.length + marks.length + failures.length > DEVTOOLS_MAX_ENTRIES ||
           retainedBytes > DEVTOOLS_MAX_RETAINED_BYTES) {
      if (logs.length > 0) {
        retainedBytes -= logs[0].message.length;
        logs.shift();
        droppedLogs++;
      } else if (marks.length > 0) {
        retainedBytes -= marks[0].length;
        marks.shift();
        droppedMarks++;
      } else if (failures.length > 0) {
        retainedBytes -= failures[0].length;
        failures.shift();
        droppedFailures++;
      } else {
        break;
      }
    }
  }
  function retainLog(level, message) {
    logs.push({ level, message });
    retainedBytes += message.length;
    evict();
  }
  function retainMark(label) {
    marks.push(label);
    retainedBytes += label.length;
    evict();
  }
  function retainFailure(message) {
    failures.push(message);
    retainedBytes += message.length;
    evict();
  }
  function clear() {
    calls.length = 0;
    logs.length = 0;
    marks.length = 0;
    failures.length = 0;
    retainedBytes = 0;
    droppedLogs = 0;
    droppedMarks = 0;
    droppedFailures = 0;
    droppedCalls = 0;
  }
  const record = (res, op) => {
    if (calls.length >= DEVTOOLS_MAX_ENTRIES) {
      calls.shift();
      droppedCalls++;
    }
    calls.push({ op, ok: res.ok, code: res.ok ? undefined : res.code });
    return res;
  };
  function checkText(field, text) {
    if (typeof text !== 'string' || text.trim().length === 0) return err('invalid_message', field + ' must not be empty');
    if (text.length > DEVTOOLS_MAX_TEXT) return err('text_too_long', field + ' must be at most 1024 characters');
    return null;
  }
  return {
    calls, logs, marks, failures, clear,
    droppedCounts: () => ({ logs: droppedLogs, marks: droppedMarks, failures: droppedFailures, calls: droppedCalls }),
    module: {
      log(level, message) {
        let res;
        if (!DEVTOOLS_LEVELS.includes(level)) res = err('invalid_level', 'unknown log level: ' + String(level));
        else res = checkText('message', message);
        if (!res) { retainLog(level, message); res = ok(null); }
        return record(res, 'log');
      },
      mark(label) {
        let res = checkText('label', label);
        if (!res) { retainMark(label); res = ok(null); }
        return record(res, 'mark');
      },
      assert(condition, message) {
        let res = checkText('message', message);
        if (!res) {
          if (!condition) { retainFailure(message); res = err('assertion_failed', message); }
          else res = ok(null);
        }
        return record(res, 'assert');
      },
      state(key) {
        let res;
        if (typeof key !== 'string' || !/^[a-z0-9_.-]{1,64}$/.test(key)) res = err('invalid_key', 'invalid state key');
        else if (key === 'frame' || key === 'credits') res = ok('0');
        else res = err('unknown_state_key', 'unknown state key: ' + key);
        return record(res, 'state');
      },
      snapshot() {
        return record(ok({ frame: 0, logs: logs.length, marks: marks.length, failures: failures.length }), 'snapshot');
      },
    },
  };
}

const FS_MAX_FILE = 1048576;
const FS_MAX_PATH = 512;

export function createUnsafeFsDouble() {
  const calls = [];
  const files = new Map([
    ['readme.txt', 'GTTS UI mod'],
    ['game/info.txt', 'GT game data'],
    ['data/state.txt', 'saved'],
  ]);
  const err = (code, message) => ({ ok: false, code, message });
  const ok = (value) => ({ ok: true, value });
  const record = (res, op, path) => {
    calls.push({ op, path, ok: res.ok, code: res.ok ? undefined : res.code });
    return res;
  };
  function checkPath(path) {
    if (typeof path !== 'string' || path.length === 0 || path.length > FS_MAX_PATH) {
      return err('invalid_path', 'path must be 1 to 512 characters');
    }
    if (path.startsWith('/')) return err('path_denied', 'absolute paths are not allowed');
    for (const ch of path) {
      const code = ch.charCodeAt(0);
      if (ch === '\\' || code < 0x20 || code === 0x7f) return err('invalid_path', 'path contains a forbidden character');
      if (ch === ':') return err('path_denied', 'drive-qualified paths are not allowed');
    }
    for (const part of path.split('/')) {
      if (part === '') return err('invalid_path', 'path contains an empty segment');
      if (part === '..' || part === '.') return err('path_denied', 'parent or dot segments are not allowed');
      if (!/^[A-Za-z0-9._-]+$/.test(part)) return err('invalid_path', 'path contains an unsupported character');
      if (part.endsWith('.')) return err('invalid_path', 'path segment must not end with a dot');
      const base = part.split('.')[0].toUpperCase();
      if (['CON', 'PRN', 'AUX', 'NUL'].includes(base) || /^(COM|LPT)[1-9]$/.test(base)) {
        return err('path_denied', 'reserved Windows device name in path');
      }
    }
    return null;
  }
  function readText(path) {
    const bad = checkPath(path);
    let res;
    if (bad) res = bad;
    else if (files.has(path)) res = ok(files.get(path));
    else res = err('not_found', 'file not found: ' + path);
    return record(res, 'readText', path);
  }
  function writeText(path, content) {
    const bad = checkPath(path);
    let res;
    if (bad) res = bad;
    else if (typeof content !== 'string' || content.length > FS_MAX_FILE) res = err('file_too_large', 'content exceeds 1 MiB');
    else if (!path.startsWith('data/')) res = err('path_denied', 'writes are restricted to data/...');
    else { files.set(path, content); res = ok(null); }
    return record(res, 'writeText', path);
  }
  function list(path) {
    const bad = checkPath(path);
    let res;
    if (bad) res = bad;
    else {
      const prefix = path + '/';
      const names = [];
      let exactFile = false;
      for (const file of files.keys()) {
        if (file === path) exactFile = true;
        if (file.startsWith(prefix)) {
          const rest = file.slice(prefix.length);
          if (!rest.includes('/')) names.push(rest);
        }
      }
      if (names.length === 0) {
        res = exactFile ? err('io_error', 'not a directory: ' + path) : err('not_found', 'directory not found: ' + path);
      } else {
        names.sort();
        res = ok(names);
      }
    }
    return record(res, 'list', path);
  }
  function exists(path) {
    const bad = checkPath(path);
    let res;
    if (bad) res = bad;
    else {
      const prefix = path + '/';
      let present = false;
      for (const file of files.keys()) {
        if (file === path || file.startsWith(prefix)) { present = true; break; }
      }
      res = ok(present);
    }
    return record(res, 'exists', path);
  }
  return { calls, files, module: { readText, writeText, list, exists } };
}

const JSON_MAX_BYTES = 65536;
const JSON_MAX_DEPTH = 32;

export function createUnsafeJsonDouble() {
  const calls = [];
  const err = (code, message) => ({ ok: false, code, message });
  const ok = (value) => ({ ok: true, value });
  const record = (res, op) => {
    calls.push({ op, ok: res.ok, code: res.ok ? undefined : res.code });
    return res;
  };
  function badString(text) {
    if (text.includes('\0')) return true;
    for (let i = 0; i < text.length; i++) {
      const c = text.charCodeAt(i);
      if (c >= 0xd800 && c <= 0xdbff) {
        const d = text.charCodeAt(i + 1);
        if (!(d >= 0xdc00 && d <= 0xdfff)) return true;
        i++;
      } else if (c >= 0xdc00 && c <= 0xdfff) {
        return true;
      }
    }
    return false;
  }
  function hasBadString(value) {
    if (typeof value === 'string') return badString(value);
    if (Array.isArray(value)) return value.some(hasBadString);
    if (value && typeof value === 'object') {
      return Object.keys(value).some((key) => badString(key) || hasBadString(value[key]));
    }
    return false;
  }
  function encodedStringLength(text) {
    let len = 2;
    for (let i = 0; i < text.length; i++) {
      const c = text.charCodeAt(i);
      if (c === 0x22 || c === 0x5c || c === 0x08 || c === 0x0c || c === 0x0a || c === 0x0d || c === 0x09) {
        len += 2;
      } else if (c < 0x20) {
        len += 6;
      } else if (c < 0x80) {
        len += 1;
      } else if (c < 0x800) {
        len += 2;
      } else if (c >= 0xd800 && c <= 0xdbff) {
        len += 4;
        i++;
      } else {
        len += 3;
      }
    }
    return len;
  }
  function encodedSize(value, depth, limit) {
    if (limit < 0) return null;
    if (value === null) return limit >= 4 ? limit - 4 : null;
    if (typeof value === 'boolean') return limit >= (value ? 4 : 5) ? limit - (value ? 4 : 5) : null;
    if (typeof value === 'number') {
      if (!Number.isFinite(value)) return { error: err('unsupported_value', 'JSON cannot encode a non-finite number') };
      const n = String(value).length;
      return limit >= n ? limit - n : null;
    }
    if (typeof value === 'string') {
      const n = encodedStringLength(value);
      return limit >= n ? limit - n : null;
    }
    if (typeof value !== 'object') return { error: err('unsupported_value', 'unsupported JSON value') };
    if (depth > JSON_MAX_DEPTH) return { error: err('depth_exceeded', 'JSON nesting exceeds 32 levels') };
    if (Array.isArray(value)) {
      if (limit < 2) return null;
      let remaining = limit - 2;
      for (let i = 0; i < value.length; i++) {
        if (i > 0) { if (remaining < 1) return null; remaining--; }
        const next = encodedSize(value[i], depth + 1, remaining);
        if (next === null) return null;
        if (typeof next === 'object') return next;
        remaining = next;
      }
      return remaining;
    }
    if (limit < 2) return null;
    let remaining = limit - 2;
    const keys = Object.keys(value);
    for (let i = 0; i < keys.length; i++) {
      if (i > 0) { if (remaining < 1) return null; remaining--; }
      const keyLen = encodedStringLength(keys[i]);
      if (remaining < keyLen + 1) return null;
      remaining -= keyLen + 1;
      const next = encodedSize(value[keys[i]], depth + 1, remaining);
      if (next === null) return null;
      if (typeof next === 'object') return next;
      remaining = next;
    }
    return remaining;
  }
  function depthOf(value, depth) {
    if (depth > JSON_MAX_DEPTH) return depth;
    if (Array.isArray(value)) {
      let max = depth;
      for (const item of value) {
        const d = depthOf(item, depth + 1);
        if (d > max) max = d;
      }
      return max;
    }
    if (value && typeof value === 'object') {
      let max = depth;
      for (const key of Object.keys(value)) {
        const d = depthOf(value[key], depth + 1);
        if (d > max) max = d;
      }
      return max;
    }
    return depth;
  }
  function hasNonFinite(value) {
    if (typeof value === 'number') return !Number.isFinite(value);
    if (Array.isArray(value)) return value.some(hasNonFinite);
    if (value && typeof value === 'object') return Object.values(value).some(hasNonFinite);
    return false;
  }
  function parse(text) {
    let res;
    if (typeof text !== 'string') res = err('invalid_input', 'JSON input must be a string');
    else if (Buffer.byteLength(text, 'utf8') > JSON_MAX_BYTES) res = err('size_exceeded', 'JSON input exceeds 65536 bytes');
    else if (text.trim().length === 0) res = err('invalid_input', 'JSON input is empty');
    else {
      try {
        const value = JSON.parse(text);
        if (hasBadString(value)) res = err('invalid_json', 'JSON strings must be valid UTF-8 without NUL');
        else if (depthOf(value, 0) > JSON_MAX_DEPTH) res = err('depth_exceeded', 'JSON nesting exceeds 32 levels');
        else res = ok(value);
      } catch (error) {
        res = err('invalid_json', 'invalid JSON');
      }
    }
    return record(res, 'parse');
  }
  function stringify(value) {
    let res;
    if (hasNonFinite(value)) res = err('unsupported_value', 'JSON cannot encode a non-finite number');
    else if (hasBadString(value)) res = err('unsupported_value', 'JSON strings must be valid UTF-8 without NUL');
    else if (depthOf(value, 0) > JSON_MAX_DEPTH) res = err('depth_exceeded', 'JSON nesting exceeds 32 levels');
    else {
      const budget = encodedSize(value, 0, JSON_MAX_BYTES);
      if (budget === null) res = err('size_exceeded', 'JSON output exceeds 65536 bytes');
      else if (typeof budget === 'object') res = budget.error;
      else {
        const encoded = JSON.stringify(value);
        if (typeof encoded !== 'string') res = err('unsupported_value', 'unsupported JSON value');
        else if (Buffer.byteLength(encoded, 'utf8') > JSON_MAX_BYTES) res = err('size_exceeded', 'JSON output exceeds 65536 bytes');
        else res = ok(encoded);
      }
    }
    return record(res, 'stringify');
  }
  return { calls, module: { parse, stringify } };
}

const MEM_MAX_BYTES = 256;

export function createUnsafeMemDouble() {
  const calls = [];
  const err = (code, message) => ({ ok: false, code, message });
  const ok = (value) => ({ ok: true, value });
  const record = (res, op, range, offset, length) => {
    calls.push({ op, range, offset, length, ok: res.ok, code: res.ok ? undefined : res.code });
    return res;
  };
  const ranges = new Map([
    ['test_block', { bytes: new Uint8Array(64), readable: true, writable: true }],
    ['ro_block', { bytes: new Uint8Array(64), readable: true, writable: false }],
    ['denied_block', { bytes: new Uint8Array(16), readable: false, writable: true }],
  ]);
  function checkRange(range) {
    if (typeof range !== 'string' || !/^[a-z0-9][a-z0-9_.-]{0,31}$/.test(range)) {
      return err('invalid_range', 'range must match [a-z0-9][a-z0-9_.-]{0,31}');
    }
    return null;
  }
  function readInt(range, offset) {
    let res;
    const bad = checkRange(range);
    const entry = ranges.get(range);
    if (bad) res = bad;
    else if (!entry) res = err('unknown_range', 'unknown memory range: ' + range);
    else if (!entry.readable) res = err('denied', 'memory range is not readable: ' + range);
    else if (offset % 4 !== 0) res = err('misaligned', 'offset must be 4-byte aligned: ' + String(offset));
    else if (offset < 0 || offset + 4 > entry.bytes.length) res = err('out_of_range', 'read outside range');
    else {
      const b = entry.bytes;
      const bits = (b[offset] | (b[offset + 1] << 8) | (b[offset + 2] << 16) | (b[offset + 3] << 24)) | 0;
      res = ok(bits);
    }
    return record(res, 'readInt', range, offset, 4);
  }
  function writeInt(range, offset, value) {
    let res;
    const bad = checkRange(range);
    const entry = ranges.get(range);
    if (bad) res = bad;
    else if (!entry) res = err('unknown_range', 'unknown memory range: ' + range);
    else if (!entry.writable) res = err('denied', 'memory range is not writable: ' + range);
    else if (offset % 4 !== 0) res = err('misaligned', 'offset must be 4-byte aligned: ' + String(offset));
    else if (offset < 0 || offset + 4 > entry.bytes.length) res = err('out_of_range', 'write outside range');
    else {
      const bits = value | 0;
      const b = entry.bytes;
      b[offset] = bits & 0xff;
      b[offset + 1] = (bits >> 8) & 0xff;
      b[offset + 2] = (bits >> 16) & 0xff;
      b[offset + 3] = (bits >>> 24) & 0xff;
      res = ok(null);
    }
    return record(res, 'writeInt', range, offset, 4);
  }
  function readBytes(range, offset, length) {
    let res;
    const bad = checkRange(range);
    const entry = ranges.get(range);
    if (bad) res = bad;
    else if (!entry) res = err('unknown_range', 'unknown memory range: ' + range);
    else if (!entry.readable) res = err('denied', 'memory range is not readable: ' + range);
    else if (!Number.isInteger(length) || length < 1 || length > MEM_MAX_BYTES) res = err('out_of_range', 'length must be 1 to 256');
    else if (offset < 0 || offset + length > entry.bytes.length) res = err('out_of_range', 'byte read outside range');
    else {
      let hex = '';
      for (let i = 0; i < length; i++) {
        const v = entry.bytes[offset + i];
        hex += (v < 16 ? '0' : '') + v.toString(16);
      }
      res = ok(hex);
    }
    return record(res, 'readBytes', range, offset, length);
  }
  return { calls, ranges, module: { readInt, writeInt, readBytes } };
}

const NET_MAX_PAYLOAD = 4096;
const NET_MAX_CONNECTIONS = 16;
const NET_MAX_LISTENERS = 4;
const NET_MAX_PENDING = 4;
const NET_MAX_UDP_SOCKETS = 4;
const NET_MAX_QUEUE_MESSAGES = 16;
const NET_MAX_QUEUE_BYTES = 16384;

export function createUnsafeNetDouble() {
  const calls = [];
  const err = (code, message) => ({ ok: false, code, message });
  const ok = (value) => ({ ok: true, value });
  const record = (res, op) => {
    calls.push({ op, ok: res.ok, code: res.ok ? undefined : res.code });
    return res;
  };
  const listeners = new Map();
  const connections = new Map();
  const sockets = new Map();
  let nextListener = 1;
  let nextConn = 1;
  let nextUdp = 1;

  function validId(id) {
    return typeof id === 'string' && /^[a-z0-9][a-z0-9_.-]{0,31}$/.test(id);
  }
  function checkId(id) {
    return validId(id) ? null : err('invalid_id', 'invalid endpoint id');
  }
  function checkPort(port) {
    return Number.isInteger(port) && port >= 1024 && port <= 65535
      ? null
      : err('invalid_endpoint', 'port must be in 1024..65535');
  }
  function checkTimeout(timeoutMs) {
    return Number.isInteger(timeoutMs) && timeoutMs >= 1 && timeoutMs <= 30000
      ? null
      : err('invalid_endpoint', 'timeoutMs must be in 1..30000');
  }
  function checkHost(host) {
    if (typeof host !== 'string' || host.length === 0 || host.length > 255 || !/^[A-Za-z0-9.:-]+$/.test(host)) {
      return { error: err('invalid_endpoint', 'invalid host') };
    }
    if (host !== '127.0.0.1' && host !== 'localhost') {
      return { error: err('endpoint_denied', 'host is not in the endpoint allowlist: ' + host) };
    }
    return { error: null, host: '127.0.0.1' };
  }
  function checkData(data) {
    if (typeof data !== 'string' || data.length === 0) return err('invalid_data', 'data must not be empty');
    if (Buffer.byteLength(data, 'utf8') > NET_MAX_PAYLOAD) return err('payload_too_large', 'data exceeds 4096 bytes');
    return null;
  }
  function queueRoom(queue, data) {
    if (queue.length >= NET_MAX_QUEUE_MESSAGES) {
      return err('queue_full', 'endpoint queue reached the 16 message limit');
    }
    let bytes = 0;
    for (const message of queue) bytes += Buffer.byteLength(message, 'utf8');
    if (bytes + Buffer.byteLength(data, 'utf8') > NET_MAX_QUEUE_BYTES) {
      return err('queue_full', 'endpoint queue reached the 16384 byte limit');
    }
    return null;
  }

  function tcpListen(port) {
    const res = (() => {
      const bad = checkPort(port);
      if (bad) return bad;
      for (const listener of listeners.values()) {
        if (listener.port === port) return err('address_in_use', 'port already in use: ' + String(port));
      }
      if (listeners.size >= NET_MAX_LISTENERS) return err('resource_limit', 'listener limit reached');
      const id = 'listener-' + (nextListener++);
      listeners.set(id, { port, pending: [] });
      return ok(id);
    })();
    return record(res, 'tcpListen');
  }
  function tcpConnect(host, port, timeoutMs) {
    const res = (() => {
      const h = checkHost(host);
      if (h.error) return h.error;
      const badPort = checkPort(port);
      if (badPort) return badPort;
      const badTimeout = checkTimeout(timeoutMs);
      if (badTimeout) return badTimeout;
      let listener = null;
      for (const l of listeners.values()) if (l.port === port) { listener = l; break; }
      if (!listener) return err('connection_failed', 'no listener at endpoint');
      if (listener.pending.length >= NET_MAX_PENDING) return err('resource_limit', 'pending connection limit reached');
      if (connections.size + 2 > NET_MAX_CONNECTIONS) return err('resource_limit', 'connection limit reached');
      const channel = { toClient: [], toServer: [], clientClosed: false, serverClosed: false };
      const clientId = 'conn-' + (nextConn++);
      const serverId = 'conn-' + (nextConn++);
      connections.set(clientId, { id: clientId, side: 0, channel });
      connections.set(serverId, { id: serverId, side: 1, channel });
      listener.pending.push(serverId);
      return ok(clientId);
    })();
    return record(res, 'tcpConnect');
  }
  function tcpAccept(listenerId, timeoutMs) {
    const res = (() => {
      const badId = checkId(listenerId);
      if (badId) return badId;
      const badTimeout = checkTimeout(timeoutMs);
      if (badTimeout) return badTimeout;
      const listener = listeners.get(listenerId);
      if (!listener) return err('unknown_endpoint', 'unknown listener: ' + listenerId);
      if (listener.pending.length === 0) return err('timeout', 'no pending connection');
      return ok(listener.pending.shift());
    })();
    return record(res, 'tcpAccept');
  }
  function tcpSend(connectionId, data) {
    const res = (() => {
      const badId = checkId(connectionId);
      if (badId) return badId;
      const badData = checkData(data);
      if (badData) return badData;
      const conn = connections.get(connectionId);
      if (!conn) return err('unknown_endpoint', 'unknown connection: ' + connectionId);
      const queue = conn.side === 0 ? conn.channel.toServer : conn.channel.toClient;
      const badQueue = queueRoom(queue, data);
      if (badQueue) return badQueue;
      queue.push(data);
      return ok(null);
    })();
    return record(res, 'tcpSend');
  }
  function tcpReceive(connectionId, maxBytes, timeoutMs) {
    const res = (() => {
      const badId = checkId(connectionId);
      if (badId) return badId;
      if (!Number.isInteger(maxBytes) || maxBytes < 1 || maxBytes > NET_MAX_PAYLOAD) {
        return err('buffer_limit', 'maxBytes must be in 1..4096');
      }
      const badTimeout = checkTimeout(timeoutMs);
      if (badTimeout) return badTimeout;
      const conn = connections.get(connectionId);
      if (!conn) return err('unknown_endpoint', 'unknown connection: ' + connectionId);
      const queue = conn.side === 0 ? conn.channel.toClient : conn.channel.toServer;
      if (queue.length > 0) {
        if (queue[0].length > maxBytes) return err('buffer_limit', 'message exceeds maxBytes');
        return ok(queue.shift());
      }
      const peerClosed = conn.side === 0 ? conn.channel.serverClosed : conn.channel.clientClosed;
      return peerClosed ? err('connection_closed', 'peer closed the connection') : err('timeout', 'no queued data');
    })();
    return record(res, 'tcpReceive');
  }
  function tcpClose(connectionId) {
    const res = (() => {
      const badId = checkId(connectionId);
      if (badId) return badId;
      const conn = connections.get(connectionId);
      if (!conn) return err('unknown_endpoint', 'unknown connection: ' + connectionId);
      if (conn.side === 0) conn.channel.clientClosed = true;
      else conn.channel.serverClosed = true;
      connections.delete(connectionId);
      return ok(null);
    })();
    return record(res, 'tcpClose');
  }
  function tcpCloseListener(listenerId) {
    const res = (() => {
      const badId = checkId(listenerId);
      if (badId) return badId;
      const listener = listeners.get(listenerId);
      if (!listener) return err('unknown_endpoint', 'unknown listener: ' + listenerId);
      for (const pendingId of listener.pending) {
        const conn = connections.get(pendingId);
        if (conn) {
          conn.channel.serverClosed = true;
          connections.delete(pendingId);
        }
      }
      listeners.delete(listenerId);
      return ok(null);
    })();
    return record(res, 'tcpCloseListener');
  }
  function udpBind(port) {
    const res = (() => {
      const bad = checkPort(port);
      if (bad) return bad;
      for (const socket of sockets.values()) {
        if (socket.port === port) return err('address_in_use', 'port already bound: ' + String(port));
      }
      if (sockets.size >= NET_MAX_UDP_SOCKETS) return err('resource_limit', 'UDP socket limit reached');
      const id = 'udp-' + (nextUdp++);
      sockets.set(id, { port, queue: [] });
      return ok(id);
    })();
    return record(res, 'udpBind');
  }
  function udpSend(socketId, host, port, data) {
    const res = (() => {
      const badId = checkId(socketId);
      if (badId) return badId;
      const h = checkHost(host);
      if (h.error) return h.error;
      const badPort = checkPort(port);
      if (badPort) return badPort;
      const badData = checkData(data);
      if (badData) return badData;
      const source = sockets.get(socketId);
      if (!source) return err('unknown_endpoint', 'unknown socket: ' + socketId);
      for (const target of sockets.values()) {
        if (target.port === port) {
          if (target.queue.length >= NET_MAX_QUEUE_MESSAGES) {
            return err('queue_full', 'endpoint queue reached the 16 message limit');
          }
          let bytes = 0;
          for (const packet of target.queue) bytes += Buffer.byteLength(packet.data, 'utf8');
          if (bytes + Buffer.byteLength(data, 'utf8') > NET_MAX_QUEUE_BYTES) {
            return err('queue_full', 'endpoint queue reached the 16384 byte limit');
          }
          target.queue.push({ data, host: '127.0.0.1', port: source.port });
          break;
        }
      }
      return ok(null);
    })();
    return record(res, 'udpSend');
  }
  function udpReceive(socketId, timeoutMs) {
    const res = (() => {
      const badId = checkId(socketId);
      if (badId) return badId;
      const badTimeout = checkTimeout(timeoutMs);
      if (badTimeout) return badTimeout;
      const socket = sockets.get(socketId);
      if (!socket) return err('unknown_endpoint', 'unknown socket: ' + socketId);
      if (socket.queue.length === 0) return err('timeout', 'no queued datagram');
      const packet = socket.queue.shift();
      return ok({ data: packet.data, host: packet.host, port: packet.port });
    })();
    return record(res, 'udpReceive');
  }
  function udpClose(socketId) {
    const res = (() => {
      const badId = checkId(socketId);
      if (badId) return badId;
      if (!sockets.has(socketId)) return err('unknown_endpoint', 'unknown socket: ' + socketId);
      sockets.delete(socketId);
      return ok(null);
    })();
    return record(res, 'udpClose');
  }

  return {
    calls,
    module: {
      tcpConnect, tcpSend, tcpReceive, tcpClose, tcpListen, tcpAccept, tcpCloseListener,
      udpBind, udpSend, udpReceive, udpClose,
    },
  };
}

const SAVE_KEY_RE = /^[A-Za-z0-9_.-]{1,64}$/;
const SAVE_FIELD_RE = /^[A-Za-z_][A-Za-z0-9_]{0,31}$/;
const SAVE_MAX_KEYS = 128;
const SAVE_MAX_TOTAL = 65536;
const SAVE_MAX_STRING = 4096;
const SAVE_MAX_RECORD_BYTES = 4096;
const SAVE_MAX_RECORD_FIELDS = 16;

export function createSaveDouble() {
  const entries = new Map();
  const calls = [];
  const err = (code, message) => ({ ok: false, code, message });
  const ok = (value) => ({ ok: true, value });
  const record = (op, key, r) => { calls.push({ op, key, ok: r.ok, code: r.ok ? undefined : r.code }); return r; };
  const keyBad = (key) => typeof key === 'string' && SAVE_KEY_RE.test(key) ? null : err('invalid_key', 'key must match [A-Za-z0-9_.-]{1,64}');
  function valueBytes(v) {
    if (typeof v === 'string') return v.length;
    if (typeof v === 'boolean') return 1;
    return 4;
  }
  function recordBytes(rec) {
    let total = 0;
    for (const [name, v] of Object.entries(rec)) total += name.length + valueBytes(v);
    return total;
  }
  function entryBytes(key, entry) {
    if (entry.kind === 'string') return key.length + 1 + entry.value.length;
    if (entry.kind === 'int') return key.length + 1 + 4;
    return key.length + 1 + recordBytes(entry.value);
  }
  function totalBytes() {
    let total = 0;
    for (const [key, entry] of entries) total += entryBytes(key, entry);
    return total;
  }
  function validateRecord(rec) {
    if (!rec || typeof rec !== 'object' || Array.isArray(rec)) return err('invalid_value', 'record must be an object');
    const keys = Object.keys(rec);
    if (keys.length < 1 || keys.length > SAVE_MAX_RECORD_FIELDS) return err('invalid_value', 'record must have 1 to 16 fields');
    for (const name of keys) {
      if (!SAVE_FIELD_RE.test(name)) return err('invalid_value', 'invalid record field: ' + name);
      const v = rec[name];
      if (!['string', 'number', 'boolean'].includes(typeof v) || (typeof v === 'number' && !Number.isInteger(v))) {
        return err('invalid_value', 'invalid record value for ' + name);
      }
      if (typeof v === 'string' && v.length > SAVE_MAX_STRING) return err('invalid_value', 'record field string too long: ' + name);
    }
    if (recordBytes(rec) > SAVE_MAX_RECORD_BYTES) return err('invalid_value', 'record exceeds 4096 byte limit');
    return null;
  }
  function store(key, entry) {
    const previous = entries.get(key);
    const next = totalBytes() - (previous ? entryBytes(key, previous) : 0) + entryBytes(key, entry);
    if (!previous && entries.size >= SAVE_MAX_KEYS) return err('save_limit', 'at most 128 keys per mod');
    if (next > SAVE_MAX_TOTAL) return err('save_limit', 'mod save data exceeds 65536 bytes');
    entries.set(key, entry);
    return null;
  }
  function read(key, kind) {
    const bad = keyBad(key);
    if (bad) return bad;
    const entry = entries.get(key);
    if (!entry) return err('key_not_found', 'missing key: ' + key);
    if (entry.kind !== kind) return err('type_mismatch', 'key has a different value type: ' + key);
    return null;
  }
  function getString(key) {
    const r = keyBad(key) || (() => { const e = entries.get(key); if (!e) return err('key_not_found', 'missing key: ' + key); if (e.kind !== 'string') return err('type_mismatch', 'key is not a string: ' + key); return ok(e.value); })();
    return record('getString', key, r);
  }
  function setString(key, value) {
    let r = keyBad(key);
    if (!r && (typeof value !== 'string' || value.length > SAVE_MAX_STRING)) r = err('invalid_value', 'string exceeds 4096 bytes');
    if (!r) r = store(key, { kind: 'string', value }) || ok(null);
    return record('setString', key, r);
  }
  function getInt(key) {
    const r = keyBad(key) || (() => { const e = entries.get(key); if (!e) return err('key_not_found', 'missing key: ' + key); if (e.kind !== 'int') return err('type_mismatch', 'key is not an int: ' + key); return ok(e.value); })();
    return record('getInt', key, r);
  }
  function setInt(key, value) {
    let r = keyBad(key);
    if (!r && (!Number.isInteger(value) || value < -2147483648 || value > 2147483647)) r = err('invalid_value', 'int out of range');
    if (!r) r = store(key, { kind: 'int', value }) || ok(null);
    return record('setInt', key, r);
  }
  function getRecord(key) {
    const r = keyBad(key) || (() => { const e = entries.get(key); if (!e) return err('key_not_found', 'missing key: ' + key); if (e.kind !== 'record') return err('type_mismatch', 'key is not a record: ' + key); return ok({ ...e.value }); })();
    return record('getRecord', key, r);
  }
  function setRecord(key, value) {
    let r = keyBad(key) || validateRecord(value);
    if (!r) r = store(key, { kind: 'record', value: { ...value } }) || ok(null);
    return record('setRecord', key, r);
  }
  function remove(key) {
    let r = keyBad(key);
    if (!r && !entries.has(key)) r = err('key_not_found', 'missing key: ' + key);
    if (!r) { entries.delete(key); r = ok(null); }
    return record('remove', key, r);
  }
  function keys() {
    const r = ok([...entries.keys()].sort());
    return record('keys', '', r);
  }
  return { entries, calls, module: { getString, setString, getInt, setInt, getRecord, setRecord, remove, keys } };
}

export function createModuleDouble(moduleId) {
  if (moduleId === 'gtts:events') return createEventsDouble();
  if (moduleId === 'gtts:ui') return createUiDouble();
  if (moduleId === 'gtts:devtools') return createDevtoolsDouble();
  if (moduleId === 'gtts:unsafe/fs') return createUnsafeFsDouble();
  if (moduleId === 'gtts:unsafe/json') return createUnsafeJsonDouble();
  if (moduleId === 'gtts:unsafe/mem') return createUnsafeMemDouble();
  if (moduleId === 'gtts:unsafe/net') return createUnsafeNetDouble();
  if (moduleId === 'gtts:data') return createDataDouble();
  if (moduleId === 'gtts:cars') return createCarsDouble();
  if (moduleId === 'gtts:gameplay') return createGameplayDouble();
  if (moduleId === 'gtts:career') return createCareerDouble();
  if (moduleId === 'gtts:save') return createSaveDouble();
  throw new Error('no test double for ' + moduleId);
}
