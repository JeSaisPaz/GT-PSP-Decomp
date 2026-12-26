/* GT PSP EBOOT 0x00368020 - correctly rounded single-precision square root */
#include "r7_libc.h"

float libc_sqrtf_soft_00368020(float x)
{
    u32 bits;
    u32 magnitude;
    u32 exponent;
    u32 mantissa;
    u32 shifts;
    u32 scaled;
    u32 remainder;
    u32 root;
    u32 accumulated;
    u32 step;
    u32 trial;
    u32 result;
    s32 unbiased;
    s32 half;

    bits = r7lc_to_bits(x);
    magnitude = bits & 0x7fffffffu;
    if (magnitude > 0x7f7fffffu) {
        if (magnitude > 0x7f800000u)
            return r7lc_from_bits(bits | 0x00400000u);
        if ((bits & 0x80000000u) != 0)
            return r7lc_from_bits(0x7fc00000u);
        return x;
    }
    if (magnitude == 0)
        return x;
    if ((bits & 0x80000000u) != 0)
        return r7lc_from_bits(0x7fc00000u);
    exponent = bits >> 23;
    mantissa = bits;
    if (magnitude <= 0x7fffffu) {
        shifts = 0;
        while ((mantissa & 0x800000u) == 0) {
            mantissa <<= 1;
            shifts++;
        }
        exponent = exponent - shifts + 1u;
    }
    scaled = (mantissa & 0x7fffffu) | 0x800000u;
    unbiased = (s32)exponent - 0x7f;
    if ((unbiased & 1) != 0)
        scaled <<= 1;
    remainder = scaled << 1;
    half = unbiased >> 1;
    root = 0;
    accumulated = 0;
    step = 0x1000000u;
    for (shifts = 0x19u; shifts != 0u; --shifts) {
        trial = root + step;
        if (!((s32)remainder < (s32)trial)) {
            remainder -= trial;
            accumulated += step;
            root = trial + step;
        }
        remainder <<= 1;
        step >>= 1;
    }
    if (remainder != 0)
        accumulated += accumulated & 1u;
    result = (accumulated >> 1) + 0x3f000000u + ((u32)half << 23);
    return r7lc_from_bits(result);
}
