// The race events of the prelude (runtime/mod/gtts/events.ts), run as plain TypeScript: one
// race_end per race, with that race's prize and not what mods added.
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { load } from './game.mjs';

const events = () => load('events.ts');

const listen = (gtts, seen, addsOnEnd = 0) =>
  gtts.on('race_end', (p) => {
    seen.push([p.finished, p.position, p.prize]);
    if (addsOnEnd) gtts.paid(addsOnEnd);
  });

test('each finished race is reported when its prize is paid, without what a mod added', () => {
  const gtts = events();
  const seen = [];
  listen(gtts, seen, 500);
  gtts.enter(1000);
  let cash = 1000;
  for (const prize of [350, 100]) {
    gtts.result(3, [1, 3, 0, 2], "0'33.000");
    assert.equal(gtts.settle('OnboardMeterRoot', cash), '');
    assert.equal(gtts.settle('PrizeRoot', cash), '');
    cash += prize;
    assert.match(gtts.settle('QuickArcadeRoot', cash), /place=2 .* prize=/);
    cash += 500;
  }
  assert.equal(gtts.leave(cash), '');
  assert.deepEqual(seen, [[true, 2, 350], [true, 2, 100]]);
});

test('a visit without a finished race ends one given up; an unpaid board is reported on leaving', () => {
  const gtts = events();
  const seen = [];
  listen(gtts, seen);
  gtts.enter(1000);
  gtts.leave(1000);
  gtts.enter(1000);
  gtts.result(0, [0], "1'00.000");
  gtts.leave(1000);
  assert.deepEqual(seen, [[false, 0, 0], [true, 1, 0]]);
});

test('courseId and owner of race_end; frames, once and off; a wrong event, handler or id is refused', () => {
  const gtts = events();
  const seen = [];
  gtts.own(1);
  gtts.launched();
  for (const mod of [0, 1]) {
    gtts.own(mod);
    gtts.on('race_end', (p) => seen.push([mod, p.courseId, p.owner]));
  }
  const id = gtts.on('frame', (p) => seen.push([p.deltaMs, p.place])).value;
  gtts.once('frame', () => seen.push('once'));
  gtts.own(-1);
  gtts.dispatch('race_start', '', null, '');
  gtts.enter(0);
  gtts.leave(0);
  assert.deepEqual(seen.splice(0), [[0, 'course_7', false], [1, 'course_7', true]]);
  gtts.raceGrid(4, 2, true);
  gtts.frame();
  gtts.raceOver();
  gtts.frame();
  assert.deepEqual(seen.splice(0), [[16, 'replay'], 'once', [16, 'menu']]);
  assert.equal(gtts.off(id).ok, true);
  gtts.frame();
  assert.deepEqual(seen, []);
  assert.deepEqual([gtts.off(id).code, gtts.off('x').code, gtts.on('nope', () => {}).code, gtts.on(5, () => {}).code, gtts.on('frame', 'x').code],
    ['invalid_subscription', 'invalid_subscription', 'invalid_event', 'invalid_event', 'invalid_handler']);
});

test('career_ready comes before the first menu after the game has put the save in place, and again after another load', () => {
  const gtts = events();
  const seen = [];
  gtts.on('career_ready', () => seen.push('ready ' + gtts.careerStands()));
  gtts.on('menu_open', (p) => seen.push(p.menuId + ' ' + gtts.careerStands()));
  gtts.dispatch('menu_open', 'BootRoot', null, 'GB');
  gtts.careerGoes();
  for (const menu of ['MovieRoot', 'GTTopRoot']) gtts.dispatch('menu_open', menu, null, 'GB');
  gtts.careerGoes();
  gtts.dispatch('menu_open', 'GTTopRoot', null, 'GB');
  assert.deepEqual(seen, ['BootRoot false', 'ready true', 'MovieRoot true', 'GTTopRoot true', 'ready true', 'GTTopRoot true']);
});

test('what a mod writes into an event reaches no other mod', () => {
  const race = (g) => { g.enter(0); g.leave(0); };
  const menu = (g) => g.dispatch('menu_open', 'GTTopRoot', null, 'GB');
  for (const [event, go, spoil] of [
    ['menu_open', menu, (p) => { p.menuId = 'Changed'; p.kind = 'race_end'; }],
    ['race_end', race, (p) => { p.position = 1; p.finished = true; p.prize = 9999; p.kind = 'menu_open'; }],
    ['race_grid', (g) => g.raceGrid(4, 2, false), (p) => { p.cars = 1; }],
    ['frame', (g) => g.frame(), (p) => { p.deltaMs = 0; p.kind = 'race_end'; }],
  ]) {
    const heard = (first) => {
      const g = events();
      const seen = [];
      const late = event === 'race_end' ? 'menu_open' : 'race_end';  // hears nothing
      g.own(0);
      g.on(event, first);
      for (const [mod, name] of [[1, event], [2, late]]) {
        g.own(mod);
        g.on(name, (p) => seen.push([mod, { ...p }]));
      }
      g.own(-1);
      go(g);
      return seen;
    };
    const plain = heard(() => {});
    assert.equal(plain.length, 1);
    assert.equal(plain[0][1].kind, event);
    assert.deepEqual(heard(spoil), plain, event);
  }
});

test('a mod that launches a race from race_end is not named the owner of the one that ended', () => {
  const g = events();
  const seen = [];
  g.own(0);
  g.on('race_end', () => g.launched());
  g.own(1);
  g.on('race_end', (p) => seen.push(p.owner));
  g.own(1);
  g.launched();
  g.own(-1);
  g.enter(0);
  g.leave(0);
  assert.deepEqual(seen, [true]);
});
