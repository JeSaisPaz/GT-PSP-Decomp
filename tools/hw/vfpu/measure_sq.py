#!/usr/bin/env python3
"""Reproduce the dense sine correction-table measurement from trap retirements.

This does NOT yet produce the full runtime table set; it records the exact
measurement that closed the dense vsin segment-63 sample (65,536/65,536 words
bit-exact) and documents why that table alone is incomplete for other segments.
"""
import struct

DENSE = 'work/hw/vfpu/dense_all.bin'

def load_words(path):
    raw = open(path, 'rb').read()
    return struct.unpack('<%dI' % (len(raw) // 4), raw)

def raw_interval(y):
    """Raw Q range that converts (raw >> 2) to the observed 22-bit float."""
    y &= 0x7fffffff
    if y == 0:
        return None
    e = (y >> 23) & 0xff
    S = 0x800000 + (y & 0x7fffff)
    n = S >> 2
    b = e - 98
    if b >= 22:
        A = n << (b - 22)
        WA = 1 << (b - 22)
    else:
        A = n >> (22 - b)
        WA = 1
    return 4 * A, 4 * (A + WA) - 1

def output_word(A):
    if A <= 0:
        return 0
    b = A.bit_length()
    e = 98 + b
    n = A >> (b - 22) if b > 22 else A << (22 - b)
    S = 4 * n
    return (e << 23) | ((S - 0x800000) & 0x7fffff)

def oldsq(u):
    t = abs(u - 512)
    return (t * t + 255) >> 8

def main():
    words = load_words(DENSE)
    job1 = words[65536:2 * 65536]
    M = -18520064
    K = []
    for u in range(1024):
        lo = -10**18
        hi = 10**18
        for x in range(u * 64, u * 64 + 64):
            iv = raw_interval(job1[x])
            t = (M * x) >> 17
            l, h = iv[0] - t, iv[1] - t
            if l > lo:
                lo = l
            if h < hi:
                hi = h
        assert lo <= hi, (u, lo, hi)
        K.append((lo, hi))

    # The correction term is quantized in 64-raw steps on this segment.
    q = [0] * 1024
    for u in range(1, 1024):
        d = (K[u][0] + K[u][1]) / 2.0 - (K[u - 1][0] + K[u - 1][1]) / 2.0
        q[u] = q[u - 1] + (1 if d > 40 else -1 if d < -40 else 0)

    Alo, Ahi = -10**18, 10**18
    for u in range(1024):
        Alo = max(Alo, K[u][0] - 64 * q[u])
        Ahi = min(Ahi, K[u][1] - 64 * q[u])
    assert Alo == Ahi, (Alo, Ahi)
    A = Alo

    for x, y in enumerate(job1):
        raw = A + ((M * x) >> 17) + 64 * q[x >> 6]
        assert output_word(raw >> 2) == y, (x, hex(y))

    for u in range(1024):
        assert q[u] == (226 * (1024 - oldsq(u))) // 1024, u

    print('bit-exact dense job1: 65536/65536, A=%d, M=%d' % (A, M))
    print('q range 0..%d; q[u] = floor(226*(1024-oldsq(u))/1024)' % max(q))
    print('open: dense job0 (sin127_s0) and seg127 reject this one-segment fit;')
    print('      joint shared-table fit still required before runtime headers.')

if __name__ == '__main__':
    main()
