// node tools/pcoptions/tests/delta.test.mjs (needs extracted/vol, the player's own data).
import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { mkdtempSync, readFileSync, readdirSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { makeDelta, parseDelta } from '../delta.mjs';

const root = resolve(fileURLToPath(import.meta.url), '../../../..');
const sha = (b) => createHash('sha256').update(b).digest('hex');

// What gtcore's delta::apply does, without its checks.
const rebuild = (d, source) =>
  Buffer.concat(d.ops.map((op) => op.insert ?? source.subarray(op.offset, op.offset + op.length)));

// The format gtcore reads; rust/gtcore/src/delta.rs has these bytes as its fixture.
const small = makeDelta(Buffer.from('The quick brown fox jumps over the lazy dog.'),
  Buffer.from('The quick brown fox jumps over the lazy dog. Twice!'));
assert.equal(small.toString('hex'),
  '475450440a01'
  + 'ef537f25c895bfa782526529a9b63d97aa631564d5d789c2b765448c8635fb6c'
  + sha(Buffer.from('The quick brown fox jumps over the lazy dog. Twice!'))
  + '33000000' + '00' + '00000000' + '2c000000' + '01' + '07000000' + Buffer.from(' Twice!').toString('hex'));

const tmp = mkdtempSync(join(tmpdir(), 'pcoptions-'));
try {
  const vol = join(root, 'extracted/vol'), out = join(tmp, 'out'), deltas = join(tmp, 'deltas');
  execFileSync('node', [join(root, 'tools/pcoptions/build.mjs'), '--vol', vol, '--out', out, '--delta', deltas]);
  for (const name of readdirSync(deltas, { recursive: true }).filter((f) => f.endsWith('.gtpd')).map((f) => f.slice(0, -5))) {
    const source = readFileSync(join(vol, name));
    const target = readFileSync(join(out, 'GT.VOL', name));
    const d = parseDelta(readFileSync(join(deltas, name + '.gtpd')));
    assert.equal(d.sourceSha, sha(source));
    assert.equal(d.targetSha, sha(target));
    assert.deepEqual(rebuild(d, source), target, name);
    // Only our additions ship: no inserted bytes hold more than 64 bytes in a row of the original.
    let inserted = 0;
    for (const { insert } of d.ops) {
      if (!insert) continue;
      inserted += insert.length;
      for (let i = 0; i + 65 <= insert.length; i++)
        assert.ok(!source.includes(insert.subarray(i, i + 65)), `${name}: original bytes inside an insert`);
    }
    console.log(`${name}: ${inserted} bytes of ${target.length} inserted`);
  }
} finally {
  rmSync(tmp, { recursive: true, force: true });
}
console.log('ok');
