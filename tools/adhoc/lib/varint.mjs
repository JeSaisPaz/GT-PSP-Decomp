// Adhoc v12 prefix VarInt codec.
// Matches EBOOT reader 0x002a25e4 and writer 0x002a1e90:
//   1..3 bytes payloads are 7/14/21 bits, 4 bytes carry 28 bits;
//   values >= 0x10000000 have no writer branch (writer emits zero bytes).

export const VARINT_MAX = 0x0fffffff;

export function encodeVarint(value) {
  if (typeof value === 'bigint') value = Number(value);
  if (!Number.isInteger(value) || value < 0 || value > VARINT_MAX) {
    throw new RangeError(`varint out of range: ${value}`);
  }
  if (value < 0x80) {
    return Uint8Array.of(value);
  }
  if (value < 0x4000) {
    return Uint8Array.of(0x80 | (value >>> 8), value & 0xff);
  }
  if (value < 0x200000) {
    return Uint8Array.of(0xc0 | (value >>> 16), (value >>> 8) & 0xff, value & 0xff);
  }
  return Uint8Array.of(
    0xe0 | (value >>> 24),
    (value >>> 16) & 0xff,
    (value >>> 8) & 0xff,
    value & 0xff,
  );
}

export function decodeVarint(reader) {
  let value = reader.u8();
  let mask = 0x80;
  let guard = 0;
  while (value & mask) {
    if (++guard > 4) throw new Error('varint too long');
    value = ((value - mask) << 8) | reader.u8();
    mask <<= 7;
  }
  return value;
}
