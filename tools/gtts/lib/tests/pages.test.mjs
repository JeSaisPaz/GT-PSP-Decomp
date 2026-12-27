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
