// The race events of the prelude (runtime/mod/gtts/events.ts), run as plain TypeScript: one
// race_end per race, with that race's prize and not what mods added.
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { createRequire } from 'node:module';

const ts = createRequire(new URL('../../../adhoc/package.json', import.meta.url))('typescript');

function events() {
  const source = readFileSync(new URL('../../../../runtime/mod/gtts/events.ts', import.meta.url), 'utf8');
  const options = { compilerOptions: { module: ts.ModuleKind.CommonJS, target: ts.ScriptTarget.ES2022 } };
  const module = { exports: {} };
  new Function('exports', ts.transpileModule(source, options).outputText)(module.exports);
  return module.exports;
}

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
