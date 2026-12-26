#!/usr/bin/env node
import { spawnSync } from 'node:child_process';
import { mkdtempSync, readFileSync, readdirSync, statSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join, dirname, resolve, relative } from 'node:path';
import { fileURLToPath } from 'node:url';

const here = dirname(fileURLToPath(import.meta.url));
const repo = resolve(here, '..', '..', '..', '..');
const cli = resolve(repo, 'tools', 'gtts', 'gtts.mjs');
const dump = resolve(repo, 'tools', 'adhoc', 'adc_dump.py');
const edited = join(here, 'edited.ts');
const originalSmall = join(repo, 'extracted', 'vol', 'projects', 'gt5m', 'config', 'gt5m.adc');
const work = mkdtempSync(join(tmpdir(), 'gtts-roundtrip-'));

function findAdc(dir, out = []) {
  for (const name of readdirSync(dir)) {
    const full = join(dir, name);
    if (statSync(full).isDirectory()) findAdc(full, out);
    else if (name.endsWith('.adc')) out.push(full);
  }
  return out;
}

let failures = 0;
function check(cond, message) {
  if (!cond) {
    failures++;
    console.error('FAIL: ' + message);
  }
}

const files = findAdc(join(repo, 'extracted', 'vol')).sort();
check(files.length === 71, 'expected 71 .adc files, got ' + files.length);

let roundtripped = 0;
for (let i = 0; i < files.length; i++) {
  const input = files[i];
  const rel = relative(repo, input);
  const tsPath = join(work, 's' + i + '.ts');
  const adcPath = join(work, 's' + i + '.adc');
  const d = spawnSync(process.execPath, [cli, 'decompile', input, '-o', tsPath], {
    cwd: repo,
    encoding: 'utf8',
  });
  if (d.status !== 0) {
    check(false, rel + ': gtts decompile exit ' + d.status + ' ' + d.stderr.slice(0, 200));
    continue;
  }
  const c = spawnSync(process.execPath, [cli, 'build', tsPath, '-o', adcPath, '--json'], {
    cwd: repo,
    encoding: 'utf8',
  });
  if (c.status !== 0) {
    let msg = c.stdout;
    try {
      const parsed = JSON.parse(c.stdout);
      msg = parsed.diagnostics.map((x) => x.code + ':' + x.message).join('; ');
    } catch {}
    check(false, rel + ': gtts build check failed ' + msg.slice(0, 300));
    continue;
  }
  const orig = readFileSync(input);
  const rebuilt = readFileSync(adcPath);
  if (Buffer.compare(orig, rebuilt) !== 0) {
    check(false, rel + ': bytes differ after gtts decompile -> gtts build');
    continue;
  }
  roundtripped++;
}

check(roundtripped === 71, 'roundtripped ' + roundtripped + '/71');

const editedOut = join(work, 'edited.adc');
const ec = spawnSync(process.execPath, [cli, 'build', edited, '-o', editedOut, '--json'], {
  cwd: repo,
  encoding: 'utf8',
});
check(ec.status === 0, 'edited.ts: gtts build exit ' + ec.status + ' ' + ec.stderr.slice(0, 200));
let parsed = null;
try { parsed = JSON.parse(ec.stdout); } catch {}
check(parsed && parsed.ok === true, 'edited.ts: expected ok json');
check(parsed && Array.isArray(parsed.warnings) &&
  parsed.warnings.some((w) => w.code === 'ANNOTATION_MISMATCH'),
  'edited.ts: expected ANNOTATION_MISMATCH warning');
let editedBytes = null;
try { editedBytes = readFileSync(editedOut); } catch {}
check(editedBytes !== null, 'edited.ts: output missing');
if (editedBytes) {
  check(Buffer.compare(editedBytes, readFileSync(originalSmall)) !== 0,
    'edited.ts: fresh layout should differ from original annotation bytes');
  const audit = spawnSync('python3', [dump, editedOut, '--stdout'], { cwd: repo, encoding: 'utf8' });
  check(audit.status === 0, 'edited.ts: adc_dump exit ' + audit.status);
  check(/gaps=0 overlaps=0 OK/.test(audit.stdout), 'edited.ts: adc_dump audit failed');
}

rmSync(work, { recursive: true, force: true });
console.log('roundtrip files=' + files.length + ' identical=' + roundtripped + ' failures=' + failures);
if (failures) process.exitCode = 1;
