/* GT PSP EBOOT 0x003624a0 - round a float to the nearest integer, ties away */
#include "r7_libc.h"

float libc_roundf_003624a0(float x)
{
    u32 bits;
    u32 exponent;
    u32 mask;
    u32 sign;
    u32 rounded;

    bits = r7lc_to_bits(x);
    exponent = ((bits & 0x7fffffffu) >> 23) - 0x7fu;
    if ((s32)exponent < 0x17) {
        mask = 0x7fffffu >> (exponent & 31u);
        if ((s32)exponent < 0) {
            sign = bits & 0x80000000u;
            if (exponent == 0xffffffffu)
                return r7lc_from_bits(sign | 0x3f800000u);
            return r7lc_from_bits(sign);
        }
        rounded = (~mask) & (bits + (0x400000u >> (exponent & 31u)));
        if ((mask & bits) == 0)
            return x;
        return r7lc_from_bits(rounded);
    }
    if (exponent == 0x80u) {
        if ((bits & 0x7fffffffu) > 0x7f800000u)
            return r7lc_from_bits(bits | 0x00400000u);
        return x;
    }
    return x;
}
