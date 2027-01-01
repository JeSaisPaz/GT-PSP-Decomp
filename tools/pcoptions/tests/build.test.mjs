// node tools/pcoptions/tests/build.test.mjs (needs extracted/vol, the player's own data).
import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { cpSync, existsSync, mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { CONTROL_ROWS, ROWS, patchLayout } from '../layout.mjs';

const root = resolve(fileURLToPath(import.meta.url), '../../../..');
const option = 'projects/gt5m/option';
const layout = readFileSync(join(root, 'extracted/vol', option, 'option.mproject'), 'utf8');

const out = patchLayout(layout);
assert.equal(out.split('name string{"PC"}').length, 3, 'our two sections: Controls and Display');
assert.ok(!/(?<!\r)\n/.test(out), 'CRLF kept');

const block = (lines, at) => {
  let depth = 0, end = at;
  do { depth += (lines[end].match(/\{/g) ?? []).length - (lines[end].match(/\}/g) ?? []).length; end++; } while (depth > 0);
  return end;
};
// The lines of the widget `name` after line `from`.
const widget = (lines, name, from = 0) => {
  const at = lines.indexOf(`name string{"${name}"}`, from) - 1;
  assert.ok(at >= 0, name);
  return lines.slice(at, block(lines, at));
};

const lines = out.split('\r\n');
const first = lines.indexOf('name string{"PC"}') - 1;
const second = lines.indexOf('name string{"PC"}', first + 2) - 1;
const sections = [[first, CONTROL_ROWS, ['key string{"KEYCONFIG"}']], [second, ROWS, []]].map(([at, rows, titleKey]) => {
  const section = lines.slice(at, block(lines, at));
  for (const [name] of rows) assert.equal(section.filter((l) => l === `name string{"${name}"}`).length, 1, name);
  assert.ok(!section.join('\n').includes('Pulldown::Item'), 'the lists are left for the script to fill');
  assert.deepEqual(section.filter((l) => l.startsWith('key string{')), titleKey, 'no text of the game\'s under our rows');
  // No row reaches into another one.
  const boxes = section.filter((l, i) => section[i - 1]?.startsWith('name string{') && section[i - 2] === 'VBox{'
    && l.startsWith('geometry')).map((l) => l.match(/\d+/g).map(Number));
  assert.equal(boxes.length, rows.length);
  for (const [i, [x, y, w, h]] of boxes.entries()) {
    for (const [x2, y2, w2, h2] of boxes.slice(i + 1)) assert.ok(x + w <= x2 || x2 + w2 <= x || y + h <= y2 || y2 + h2 <= y, rows[i][0]);
  }
  return section;
});

// The Controls section is inside the Controls page, whose pad picture and lists are hidden.
const body = lines.indexOf('name string{"Body"}');
const device = widget(lines, 'Device', body);
const clip = widget(device, 'ScrollClip');
assert.ok(clip.includes('name string{"PC"}') && device.includes('name string{"ScrollBar"}'), 'the page scrolls');
for (const name of ['Title', 'PlaceHolderL', 'Outline', 'PlaceHolderR']) assert.equal(widget(device, name)[2], 'visible digit{0}', name);

// The Display section is first on the "Other" page, which keeps only our rows and "Restore Default".
assert.equal(lines.indexOf('name string{"Battle"}'), second + sections[1].length + 1);
const battle = widget(lines, 'Battle');
assert.equal(battle[2], 'visible digit{0}');
const misc = widget(lines, 'Misc', second + sections[1].length + battle.length);
for (const name of ['Title', 'DataInstall', 'ExportData', 'Title0']) {
  assert.equal(widget(misc, name)[2], 'visible digit{0}', name);
}
assert.ok(!widget(misc, 'Default').includes('visible digit{0}'), 'Restore Default stays');
// What a PC has no use for.
assert.equal(widget(lines, 'SpeakerEQ')[2], 'visible digit{0}');
assert.equal(widget(widget(lines, 'Display'), 'Mode')[2], 'visible digit{0}');

// Without our sections, the rest differs from the player's file only in these lines.
lines.splice(second, sections[1].length);
const scroller = clip.length + widget(device, 'ScrollBar').length;
lines.splice(lines.indexOf('name string{"ScrollClip"}', lines.indexOf('name string{"Device"}', body)) - 1, scroller);
const before = layout.split('\r\n');
const added = lines.filter((l) => l === 'visible digit{0}').length - before.filter((l) => l === 'visible digit{0}').length;
assert.equal(added, 11);
const changes = [];
for (let i = 0, j = 0; j < lines.length; i++, j++) {
  if (lines[j] === 'visible digit{0}' && before[i] !== 'visible digit{0}') j++;
  if (lines[j] !== before[i]) changes.push(`${before[i]} -> ${lines[j]}`);
}
assert.deepEqual(changes.sort(), [
  'children[2]{ -> children[3]{',
  'children[6]{ -> children[8]{',
  'geometry rectangle{0 68 468 98} -> geometry rectangle{0 310 468 18}',
  'geometry rectangle{238 68 212 18} -> geometry rectangle{238 0 212 18}',
  'key string{"TITLE_MISC"} -> text string{"Display"}',
]);

assert.throws(() => patchLayout(layout.replace('name string{"Display"}', 'name string{"Dsplay"}')),
  /anchor missing: Display/);

// A disc whose layout does not match leaves nothing behind.
const tmp = mkdtempSync(join(tmpdir(), 'pcoptions-'));
try {
  const vol = join(tmp, 'vol'), dest = join(tmp, 'out');
  mkdirSync(join(vol, option), { recursive: true });
  cpSync(join(root, 'extracted/vol', option, 'option.adc'), join(vol, option, 'option.adc'));
  writeFileSync(join(vol, option, 'option.mproject'), 'Project{\r\n}\r\n');
  assert.throws(() => execFileSync('node', [join(root, 'tools/pcoptions/build.mjs'), '--vol', vol, '--out', dest],
    { stdio: 'pipe' }), (e) => e.status === 1 && /anchor missing/.test(String(e.stderr)));
  assert.ok(!existsSync(dest), 'nothing written');

  execFileSync('node', [join(root, 'tools/pcoptions/build.mjs'), '--vol', join(root, 'extracted/vol'), '--out', dest]);
  assert.equal(readFileSync(join(dest, 'GT.VOL', option, 'option.mproject'), 'utf8'), out);
  const script = readFileSync(join(dest, 'GT.VOL', option, 'option.adc'));
  assert.ok(script.includes('Borderless') && script.includes('clear_air'), 'the script holds our rows');
  assert.ok(script.includes('Annuler'), 'a binding row can be cancelled');

  // Same for a script that does not match.
  const other = join(tmp, 'other');
  writeFileSync(join(vol, option, 'option.mproject'), layout);
  cpSync(join(root, 'extracted/vol/projects/gt5m/cursor/cursor.adc'), join(vol, option, 'option.adc'));
  assert.throws(() => execFileSync('node', [join(root, 'tools/pcoptions/build.mjs'), '--vol', vol, '--out', other],
    { stdio: 'pipe' }), (e) => e.status === 1 && /anchor missing: reflectMisc/.test(String(e.stderr)));
  assert.ok(!existsSync(other), 'nothing written');
} finally {
  rmSync(tmp, { recursive: true, force: true });
}
console.log('ok');
