/* GT PSP EBOOT 0x0036df2c - unpack a float word into class, sign, exponent and mantissa */
#include "r7_libc.h"

void libc_unpack_float_0036df2c(const u32 *bits_ptr, R7FloatParts *parts)
{
    u32 bits;
    u32 exponent;
    u32 fraction;
    s32 exp;

    bits = *bits_ptr;
    parts->sign = bits >> 31;
    exponent = (bits & 0x7fffffffu) >> 23;
    fraction = bits & 0x7fffffu;
    if (exponent == 0) {
        if (fraction == 0) {
            parts->kind = 2;
            return;
        }
        fraction <<= 7;
        parts->exponent = -126;
        parts->kind = 3;
        if (fraction < 0x40000000u) {
            exp = -0x7e;
            do {
                fraction <<= 1;
                exp--;
            } while (fraction < 0x40000000u);
            parts->exponent = exp;
        }
        parts->mantissa = fraction;
        return;
    }
    if (exponent != 0xffu) {
        parts->mantissa = (fraction << 7) | 0x40000000u;
        parts->exponent = (s32)exponent - 0x7f;
        parts->kind = 3;
        return;
    }
    if (fraction == 0) {
        parts->kind = 4;
        return;
    }
    if ((bits & 0x100000u) == 0) {
        parts->kind = 1;
        parts->mantissa = fraction;
        return;
    }
    parts->kind = 0;
    parts->mantissa = fraction;
}
