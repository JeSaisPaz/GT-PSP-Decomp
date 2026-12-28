// The pages of mods (runtime/mod/gtts/pages.ts), run as plain TypeScript: what the library keeps of them.
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { load } from './game.mjs';

Object.defineProperty(Array.prototype, 'size', { configurable: true, get() { return this.length; } });

test('the functions of a page go with it, and those of a mod when it is stopped', () => {
  const heard = [];
  let mod = 0, count = 0, handlers = {}, stop;
  const live = load('pages.ts', {
    'main::menu::MFunctionEvent': (work) => work,
    'gtts:tiles::context': { getCurrentPage: () => ({ name: 'GTTopRoot' }), pushEvent() {} },
    'gtts:events::racing': () => false, 'gtts:events::where': () => 0, 'gtts:events::owner': () => mod,
    'gtts:events::onFrame': () => {}, 'gtts:events::onStop': (work) => { stop = work; },
    'gtts:events::success': (value) => ({ ok: true, value }), 'gtts:events::answer': (told) => told,
    'gtts:events::call': (of, handler) => heard.push([of, handler()]),
    'gtts:events::host': (name, args) => ({
      'ui.ready': () => true, 'ui.cars': () => [], 'ui.view': () => null,
      'ui.open': () => ({ ok: true, value: 'page' + ++count }), 'ui.close': () => ({ ok: true, value: args[0] }),
    })[name](),
    'gtts:std::map_keys': (map) => Object.keys(handlers = map),
    'gtts:std::map_delete': (map, key) => delete (handlers = map)[key],
  });
  const open = (of) => { mod = of; return live.openPage({ onClose: () => 'closed', items: [] }).value; };
  for (let i = 0; i < 3; ++i) assert.equal(live.closePage(open(1)).ok, true);
  assert.deepEqual([heard, Object.keys(handlers)], [[[1, 'closed'], [1, 'closed'], [1, 'closed']], []]);
  const kept = open(2);
  open(1);
  open(1);
  stop(1);
  assert.deepEqual([heard.length, Object.keys(handlers)], [3, [kept]]);
});
