/* GT PSP EBOOT 0x0036e314 - unpack a split double into class, sign, exponent and mantissa */
#include "r7_libc.h"

void libc_unpack_double_0036e314(const R7DoubleWords *words, R7DoubleParts *parts)
{
    u32 high;
    u32 low;
    u32 exponent;
    u32 frac_hi;
    u32 upper;
    u32 lower;
    s32 exp;

    high = words->high;
    low = words->low;
    exponent = (high & 0x7fffffffu) >> 20;
    parts->sign = high >> 31;
    frac_hi = high & 0xfffffu;
    if (exponent == 0) {
        if (low == 0 && frac_hi == 0) {
            parts->kind = 2;
            return;
        }
        upper = (low >> 24) | (frac_hi << 8);
        lower = low << 8;
        parts->exponent = -1022;
        parts->kind = 3;
        if (upper < 0x10000000u) {
            exp = -0x3fe;
            do {
                upper = (lower >> 31) | (upper << 1);
                lower <<= 1;
                exp--;
            } while (upper < 0x10000000u);
            parts->exponent = exp;
        }
        parts->mantissa_lo = lower;
        parts->mantissa_hi = upper;
        return;
    }
    if (exponent != 0x7ffu) {
        parts->mantissa_lo = low << 8;
        parts->mantissa_hi = (((low >> 24) | (frac_hi << 8)) | 0x10000000u);
        parts->exponent = (s32)exponent - 0x3ff;
        parts->kind = 3;
        return;
    }
    if (low == 0 && frac_hi == 0) {
        parts->kind = 4;
        return;
    }
    if ((high & 0x80000u) == 0) {
        parts->kind = 1;
        parts->mantissa_lo = low;
        parts->mantissa_hi = frac_hi;
        return;
    }
    parts->kind = 0;
    parts->mantissa_lo = low;
    parts->mantissa_hi = frac_hi;
}
