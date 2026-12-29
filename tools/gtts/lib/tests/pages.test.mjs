// The double of the pages against the cases the C++ model is tested with (runtime/mod/tests/pages_tests.cpp).
import assert from 'node:assert/strict';
import { test } from 'node:test';
import { createPagesDouble } from './pages_double.mjs';

const f = () => {};
const make = () => createPagesDouble({ picture: (n) => n === 'logo', car: (c) => c === 'r34_gtr_v_99' }, { en: { hello: 'Hello {1}, {2}' }, fr: { hello: 'Bonjour {1}' } });
const refused = (page) => { const r = make().module.openPage(page); return r.ok ? '' : `${r.code}: ${r.message}`; };
const slider = (min, max, step, value) => ({ title: 'x', items: [{ kind: 'slider', min, max, step, value, onChange: f }] });

test('what is no page is refused with the item and the field', () => {
  assert.equal(refused({ title: 'x', items: [] }), '');
  assert.equal(refused({ title: 'x' }), 'invalid_page: page: items is missing');
  assert.equal(refused({ title: 'x', items: [{ kind: 'button' }] }), 'invalid_page: item "item1": onPress must be a function');
  assert.equal(refused({ title: 'x', items: [{ id: 'a', kind: 'gap' }, { id: 'a', kind: 'gap' }] }), 'invalid_page: two items have the id a');
  assert.match(refused({ title: 'x', items: [{ kind: 'picture', picture: 'none' }] }), /^unknown_picture/);
  assert.match(refused({ title: 'x', items: [{ kind: 'cars', cars: ['no_car'], onPress: f }] }), /^unknown_car/);
  for (const bad of [slider(0, 0, 1, 0), slider(0, 10, 0, 0), slider(0, 1, 2, 0), slider(0, 1e6, 1, 0), slider(0, 10, 1, 11), slider(NaN, 10, 1, 1)]) assert.match(refused(bad), /^invalid_page/);
  assert.match(refused({ title: 'x', items: Array.from({ length: 301 }, () => ({ kind: 'gap' })) }), /at most 300/);
});

test('a map is alone on its page and its places stay on the screen', () => {
  const at = (id, x = 0, y = 0) => ({ id, x, y, width: 40, height: 40 });
  const map = (places, more = {}) => ({ title: 'x', items: [{ kind: 'map', id: 'w', picture: 'logo', places, onPress: f, ...more }] });
  assert.equal(refused(map([at('a'), at('b', 100)], { chosen: 'b' })), '');
  assert.match(refused(map([])), /1 to 32 places/);
  assert.match(refused(map([at('a'), at('a', 50)])), /used twice/);
  assert.match(refused(map([at('a', 450)])), /on the screen/);
  assert.match(refused(map([at('a')], { chosen: 'z' })), /chosen/);
  assert.match(refused(map([{ ...at('a'), picture: 'none' }])), /^unknown_picture/);
  assert.equal(refused({ title: 'x', items: [...map([at('a')]).items, { kind: 'gap' }] }), 'invalid_page: page: a map or a card row must be the only item');
});

test('a map may draw, leave out its bars and tell which place is chosen', () => {
  const told = [];
  const map = (more, place = {}) => ({ title: 'x', items: [{ kind: 'map', id: 'w', picture: 'logo', onPress: f, places: [{ id: 'a', x: 0, y: 0, width: 40, height: 40, ...place }], ...more }] });
  const text = { shape: 'text', x: 1, y: 2, text: 'Day 214' };
  assert.equal(refused(map({ frame: false, draw: [text, { ...text, width: 80 }], onChoose: f }, { draw: [text] })), '');
  assert.match(refused(map({ draw: Array(65).fill(text) })), /at most 64 shapes/);
  assert.match(refused(map({}, { draw: Array(17).fill(text) })), /place 1: draw must be a list of at most 16/);
  assert.match(refused(map({ draw: [{ ...text, width: 0 }] })), /width must be from 1 to 480/);
  assert.match(refused(map({ frame: 1 })), /frame must be true or false/);
  assert.match(refused(map({ onChoose: 5 })), /onChoose must be a function/);
  const { module, drive } = make();
  module.openPage(map({ onChoose: (e) => told.push(e.place) }));
  drive.choose('w', 'a');
  assert.deepEqual(told, ['a']);
});

test('a car stands on a page, in its box, until it is taken away', () => {
  const page = (car) => ({ title: 'x', items: [], car });
  assert.equal(refused(page({ carId: 'r34_gtr_v_99', colour: 1, text: '280 PS', x: 20, y: 44, width: 216, height: 112 })), '');
  assert.equal(refused(page({ colour: 1 })), 'invalid_page: page: car: carId is missing');
  assert.match(refused(page({ carId: 'no_car' })), /^unknown_car/);
  assert.match(refused(page({ carId: 'r34_gtr_v_99', x: 0 })), /y is missing/);
  assert.match(refused(page({ carId: 'r34_gtr_v_99', x: 300, y: 0, width: 200, height: 100 })), /on the screen/);
  const { module, drive } = make();
  const { value: id } = module.openPage(page({ carId: 'r34_gtr_v_99', colour: 1 }));
  assert.ok(module.updatePage(id, { car: { text: 'Sold' } }).ok);
  assert.deepEqual(drive.page().car, { carId: 'r34_gtr_v_99', colour: 1, text: 'Sold' });
  assert.ok(module.updatePage(id, { car: { carId: '' } }).ok);
  assert.equal(drive.page().car, undefined);
});

test('a card row is alone on its page and its cards are the mod\'s pictures', () => {
  const card = (id) => ({ id, picture: 'logo' });
  const row = (cards, more = {}) => ({ title: 'x', items: [{ kind: 'cards', id: 'r', cards, onPress: f, ...more }] });
  assert.equal(refused(row([card('a'), { ...card('b'), badge: 'logo', disabled: true }], { chosen: 'b' })), '');
  assert.match(refused(row([])), /1 to 200 cards/);
  assert.match(refused(row([card('a'), card('a')])), /used twice/);
  assert.match(refused(row([{ id: 'a' }])), /picture is missing/);
  assert.match(refused(row([{ ...card('a'), badge: 'none' }])), /^unknown_picture/);
  assert.match(refused(row([card('a')], { chosen: 'z' })), /chosen/);
  assert.match(refused({ title: 'x', items: [...row([card('a')]).items, { kind: 'gap' }] }), /must be the only item/);
});

test('a change sets what it names, or nothing at all', () => {
  const { module, drive } = make();
  const { value: id } = module.openPage({ title: 'One', items: [{ kind: 'toggle', id: 't', text: 'T', on: true, onChange: f }] });
  assert.ok(module.updatePage(id, { items: [{ id: 't', text: 'U' }] }).ok);
  assert.deepEqual([drive.page().items[0].text, drive.page().items[0].on], ['U', true]);
  assert.equal(module.updatePage(id, { title: 'Two', items: [{ id: 't', on: 5 }] }).code, 'invalid_page');
  assert.equal(drive.page().title, 'One');
  assert.equal(module.updatePage(id, { items: [{ text: 'x' }] }).code, 'invalid_page');
});

test('Back closes a page, or asks its mod', () => {
  const { module, drive, pages, state } = make();
  const told = [];
  module.openPage({ title: 'One', items: [], onClose: () => told.push('closed') });
  module.openPage({ title: 'Two', items: [], onBack: () => module.ask({ text: 'Leave?', buttons: ['Yes', 'No'], onAnswer: (e) => e.button === 0 && module.closePage() }) });
  drive.back();
  assert.equal(pages.length, 2);
  assert.equal(module.ask({ text: 'x' }).code, 'busy');
  drive.answer(0);
  drive.back();
  assert.deepEqual([pages.length, told], [0, ['closed']]);
  state.place = 'race';
  assert.equal(module.openPage({ title: 'x', items: [] }).code, 'not_in_menu');
});

test('texts come in the language, else in English, else as the key', () => {
  const { module, state } = make();
  assert.equal(module.text('hello', ['Ada']), 'Hello Ada, {2}');
  state.language = 'fr';
  assert.equal(module.text('hello', ['Ada']), 'Bonjour Ada');
  assert.equal(module.text('none'), 'none');
  assert.equal(module.language(), 'fr');
});
