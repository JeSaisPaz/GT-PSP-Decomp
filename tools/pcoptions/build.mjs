#!/usr/bin/env node
// Builds the built-in "PC Options" from the player's own data:
//   node tools/pcoptions/build.mjs --vol <extracted vol> --out <dir> [--delta <dir>]
// <dir> is what gt_play/gt_headless take as --builtin. --delta also writes <file>.gtpd, the part a
// launcher may carry (see delta.mjs). Nothing is written unless every step works.
import { execFileSync } from 'node:child_process';
import { mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { parseArgs } from 'node:util';
import { emitModule, parseModule } from '../adhoc/lib/adc.mjs';
import { embedAnnotation } from '../adhoc/lib/annotations.mjs';
import { spliceMethods } from '../adhoc/lib/splice.mjs';
import { decompileIR } from '../gtts/decompiler/decompile.mjs';
import { makeDelta } from './delta.mjs';
import { patchLayout } from './layout.mjs';
import { patchMenu, patchMovie } from './menu.mjs';
import { patchRace } from './race.mjs';
import { patchScript } from './script.mjs';

const GTTS = fileURLToPath(new URL('../gtts/gtts.mjs', import.meta.url));

// The disc's script with our methods: decompile, edit, compile, keep only the edited methods.
function buildScript(adc, patch) {
  const parse = () => parseModule(adc);
  const { ts, changed } = patch(embedAnnotation(decompileIR(parse()), parse()));
  const tmp = mkdtempSync(join(tmpdir(), 'pcoptions-'));
  try {
    writeFileSync(join(tmp, 'script.ts'), ts);
    execFileSync(process.execPath, [GTTS, 'build', join(tmp, 'script.ts'), '-o', join(tmp, 'script.adc')],
      { stdio: 'pipe' });
    return emitModule(spliceMethods(parse(), parseModule(new Uint8Array(readFileSync(join(tmp, 'script.adc')))), changed));
  } finally {
    rmSync(tmp, { recursive: true, force: true });
  }
}

// Every file of the game we change.
const script = (patch) => (adc) => buildScript(new Uint8Array(adc), patch);
const PATCHES = {
  'projects/gt5m/option/option.mproject': (text) => patchLayout(text.toString('utf8')),
  'projects/gt5m/option/option.adc': script(patchScript),
  'projects/gt5m/arcade/arcade.adc': script(patchMenu),
  'projects/gt5m/play_movie/play_movie.adc': script(patchMovie),
  'projects/gt5m/race/race.adc': script(patchRace),
};

try {
  const { values } = parseArgs({ options: { vol: { type: 'string' }, out: { type: 'string' }, delta: { type: 'string' } } });
  if (!values.vol || !values.out) throw new Error('usage: build.mjs --vol <extracted vol> --out <dir> [--delta <dir>]');
  const files = Object.entries(PATCHES).map(([name, patch]) => {
    const source = readFileSync(join(values.vol, name));
    return [name, source, Buffer.from(patch(source))];
  });
  const write = (path, bytes) => {
    mkdirSync(dirname(path), { recursive: true });
    writeFileSync(path, bytes);
  };
  for (const [name, source, bytes] of files) {
    write(join(values.out, 'GT.VOL', name), bytes);
    if (values.delta) write(join(values.delta, name + '.gtpd'), makeDelta(source, bytes));
  }
} catch (e) {
  console.error('pcoptions: ' + e.message);
  process.exitCode = 1;
}
