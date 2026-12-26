/* GT PSP EBOOT 0x0036e564 - pack float parts back into a float word */
#include "r7_libc.h"

float libc_pack_float_0036e564(const R7FloatParts *parts)
{
    u32 kind;
    u32 mantissa;
    u32 sign;
    u32 shift;
    u32 rounded;
    u32 low_bits;
    u32 exp_bits;
    s32 exponent;

    kind = parts->kind;
    mantissa = parts->mantissa;
    sign = parts->sign;
    if (kind < 2)
        return r7lc_from_bits(((mantissa & 0x7fffffu) | 0x7f8fffffu) | (sign << 31));
    if (kind != 4) {
        if (kind == 2 || mantissa == 0)
            return r7lc_from_bits(sign << 31);
        exponent = parts->exponent;
        if (exponent < -0x7e) {
            shift = (u32)((-exponent) - 0x7e);
            rounded = 0;
            low_bits = 0;
            if ((s32)shift < 0x1a) {
                low_bits = (mantissa & ((1u << (shift & 31u)) - 1u)) != 0;
                mantissa >>= (shift & 31u);
                rounded = mantissa | low_bits;
                low_bits = (mantissa & 0x7fu) | low_bits;
            }
            if (low_bits == 0x40u) {
                if ((rounded & 0x80u) != 0)
                    rounded += 0x40u;
            } else {
                rounded += 0x3fu;
            }
            return r7lc_from_bits(((rounded & 0x3fffffffu) >> 7)
                                  | (((u32)(0x3fffffffu < rounded)) << 23)
                                  | (sign << 31));
        }
        if (exponent < 0x80) {
            exp_bits = (u32)exponent + 0x7fu;
            if ((mantissa & 0x7fu) == 0x40u) {
                if ((mantissa & 0x80u) != 0)
                    mantissa += 0x40u;
            } else {
                mantissa += 0x3fu;
            }
            if ((s32)mantissa < 0) {
                mantissa >>= 1;
                exp_bits = (u32)exponent + 0x80u;
            }
            return r7lc_from_bits(((mantissa & 0x3fffffffu) >> 7)
                                  | ((exp_bits & 0xffu) << 23)
                                  | (sign << 31));
        }
    }
    return r7lc_from_bits((sign << 31) | 0x7f800000u);
}
