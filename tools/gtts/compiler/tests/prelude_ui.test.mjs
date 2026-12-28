// The tiles and pictures of the prelude (runtime/mod/gtts/ui_state.ts and events.ts), run as plain
// TypeScript, against the test double authors get: same answers, and no mod reaches another's.
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { load } from './game.mjs';
import { createUiDouble } from '../../lib/tests/doubles.mjs';

const answer = (r) => (r.ok ? 'ok' : r.code + ': ' + r.message);

test('tiles are checked as in the double', () => {
  const live = load('ui_state.ts');
  const double = createUiDouble({ pictures: ['logo'] }).module;
  const tile = (id, title = 'Title', subtitle = '', picture = 'logo') => ({ id, title, subtitle, picture });
  const cases = [
    tile(''), tile('Bad ID!'), tile('_a'), tile('a'.repeat(33)), tile('a'.repeat(32)), tile('a.b-c_d'),
    tile('t1', ''), tile('t1', ' \t\n'), tile('t1', 'x'.repeat(33)), tile('t1', 'x'.repeat(32), 'y'.repeat(41)),
    tile('t1', 'x'.repeat(32), 'y'.repeat(40)), tile('t1'), tile('t2', 'T', '', ''), tile('t2', 'T', '', 'missing'),
    tile('t2', 'T', '', '../x'),
    ...Array.from({ length: 8 }, (_, i) => tile('n' + i)),
  ];
  for (const t of cases) {
    const got = answer(live.addTile(0, t.id, t.title, t.subtitle, t.picture, t.picture === 'logo'));
    assert.equal(got, answer(double.registerMenuTile(t)), JSON.stringify(t));
  }
  assert.equal(answer(live.addTile(0, 'n9', 'T', '', 'logo', true)), 'tile_limit: at most 8 tiles per mod');
  for (const id of ['n0', 'n0', '', 'Bad']) assert.equal(answer(live.removeTile(0, id)), answer(double.removeMenuTile(id)), id);
  assert.deepEqual(live.ownTiles(0).value.map((t) => ({ ...t })), double.menuTiles().value);
});

test('a tile without a picture has the built-in one, a wrong name is refused', () => {
  const live = load('ui_state.ts');
  const double = createUiDouble({ pictures: [] }).module;
  assert.equal(answer(double.registerMenuTile({ id: 'plain', title: 'T' })), 'ok');
  // What ui.ts passes on when the mod names no picture.
  assert.equal(answer(live.addTile(0, 'plain', 'T', '', '@default', false)), 'ok');
  assert.equal(live.at(0).tile.picture, '@default');
  assert.deepEqual(live.ownTiles(0).value.map((t) => ({ ...t })), double.menuTiles().value);
  const wrong = answer(live.addTile(0, 'wrong', 'T', '', 'missing', false));
  assert.equal(wrong, 'unknown_picture: the mod has no picture missing');
  assert.equal(wrong, answer(double.registerMenuTile({ id: 'wrong', title: 'T', picture: 'missing' })));
  assert.equal(live.count(), 1);
});

test('pictures are checked as in the double', () => {
  const live = load('ui_state.ts');
  const double = createUiDouble({ pictures: ['logo'] }).module;
  const max = 0x7fffffff;
  for (const [id, picture, x, y, width, height] of [
    ['a', 'logo', 0, 0, 480, 272], ['a', 'logo', 479, 271, 1, 1], ['a', 'logo', 1, 0, 480, 272], ['a', 'logo', 0, 1, 480, 272],
    ['a', 'logo', -1, 0, 8, 8], ['a', 'logo', 0, -1, 8, 8], ['a', 'logo', 0, 0, 0, 8], ['a', 'logo', 0, 0, 8, -8],
    ['a', 'logo', max, 0, max, 8], ['', 'logo', 0, 0, 8, 8], ['a', '', 0, 0, 8, 8], ['a', 'other', 0, 0, 8, 8],
  ]) {
    assert.equal(answer(live.checkPicture(id, picture, picture === 'logo', x, y, width, height)),
      answer(double.drawPicture({ id, picture, x, y, width, height })), [id, picture, x, y, width, height].join());
  }
});

test('a mod sees and changes its own tiles only, and gets copies', () => {
  const live = load('ui_state.ts');
  for (const owner of [0, 3]) assert.equal(answer(live.addTile(owner, 'same', 'Of ' + owner, '', 'logo', true)), 'ok');
  assert.equal(answer(live.removeTile(1, 'same')), 'unknown_tile: unknown tile: same');
  const copy = live.ownTiles(3).value;
  assert.equal(copy.length, 1);
  copy[0].title = 'changed';
  copy.push(copy[0]);
  assert.equal(live.ownTiles(3).value[0].title, 'Of 3');
  assert.equal(answer(live.removeTile(3, 'same')), 'ok');
  assert.equal(live.count(), 1);
  assert.equal(live.at(0).owner, 0);
});

test('tile_press reaches the mod that owns the tile, all its handlers and nobody else', () => {
  const events = load('events.ts');
  const heard = [];
  for (const [mod, name] of [[0, 'a'], [1, 'b'], [1, 'c']]) {
    events.own(mod);
    events.on('tile_press', (p) => heard.push([name, p.tileId, events.owner()]));
  }
  events.own(-1);
  events.press(1, 'x', null);
  assert.deepEqual(heard, [['b', 'x', 1], ['c', 'x', 1]]);
  assert.equal(events.owner(), -1);
  assert.equal(events.current(), null);
});
