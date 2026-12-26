// The binary difference the launcher carries instead of game files; rust/gtcore/src/delta.rs applies it.
//   "GTPD\n" 0x01, SHA-256 of the source, SHA-256 of the result, u32 result length, then operations:
//   0x00 u32 offset u32 length      copy from the source
//   0x01 u32 length, the bytes      insert
// Numbers are little-endian.
import { createHash } from 'node:crypto';

const MAGIC = Buffer.from('GTPD\n\x01');
// Any run of the source this long is copied, so an insert never carries one.
const MIN_COPY = 16;

const sha = (bytes) => createHash('sha256').update(bytes).digest();
const u32 = (n) => { const b = Buffer.alloc(4); b.writeUInt32LE(n); return b; };

export function makeDelta(source, target) {
  const seeds = new Map(); // MIN_COPY bytes -> where they start in the source
  const key = (bytes, i) => bytes.toString('latin1', i, i + MIN_COPY);
  for (let i = 0; i + MIN_COPY <= source.length; i++) {
    const at = seeds.get(key(source, i));
    if (at) at.push(i);
    else seeds.set(key(source, i), [i]);
  }
  const out = [MAGIC, sha(source), sha(target), u32(target.length)];
  let literal = 0;
  const flush = (end) => {
    if (end > literal) out.push(Buffer.of(1), u32(end - literal), target.subarray(literal, end));
  };
  for (let i = 0; i < target.length;) {
    let offset = 0, length = 0;
    for (const at of (i + MIN_COPY <= target.length && seeds.get(key(target, i))) || []) {
      let n = MIN_COPY;
      while (i + n < target.length && target[i + n] === source[at + n]) n++;
      if (n > length) [offset, length] = [at, n];
    }
    if (!length) { i++; continue; }
    flush(i);
    out.push(Buffer.of(0), u32(offset), u32(length));
    literal = i += length;
  }
  flush(target.length);
  return Buffer.concat(out);
}

export function parseDelta(delta) {
  const ops = [];
  for (let i = 74; i < delta.length;) {
    if (delta[i] === 0) {
      ops.push({ offset: delta.readUInt32LE(i + 1), length: delta.readUInt32LE(i + 5) });
      i += 9;
    } else {
      const length = delta.readUInt32LE(i + 1);
      ops.push({ insert: delta.subarray(i + 5, i + 5 + length) });
      i += 5 + length;
    }
  }
  return { sourceSha: delta.toString('hex', 6, 38), targetSha: delta.toString('hex', 38, 70), ops };
}
