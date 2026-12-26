/* GT PSP EBOOT 0x00362684 - truncate a float toward zero */
#include "r7_libc.h"

float libc_truncf_00362684(float x)
{
    u32 bits;
    u32 exponent;
    u32 sign;
    u32 result;

    bits = r7lc_to_bits(x);
    exponent = ((bits & 0x7fffffffu) >> 23) - 0x7fu;
    sign = bits & 0x80000000u;
    if ((s32)exponent < 0x17) {
        result = (bits & ~(0x7fffffu >> (exponent & 31u))) | sign;
        if ((s32)exponent < 0)
            return r7lc_from_bits(sign);
        return r7lc_from_bits(result);
    }
    if (exponent == 0xffu) {
        if ((bits & 0x7fffffffu) > 0x7f800000u)
            return r7lc_from_bits(bits | 0x00400000u);
        return x;
    }
    return x;
}
