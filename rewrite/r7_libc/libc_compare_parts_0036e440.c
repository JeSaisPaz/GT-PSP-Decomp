/* GT PSP EBOOT 0x0036e440 - compare two unpacked double records */
#include "r7_libc.h"

s32 libc_compare_parts_0036e440(const R7DoubleParts *a, const R7DoubleParts *b)
{
    u32 kind_a;
    u32 kind_b;
    u32 sign_a;
    u32 hi_a;
    u32 hi_b;

    kind_a = a->kind;
    if (kind_a < 2)
        return 1;
    kind_b = b->kind;
    if (kind_b < 2)
        return 1;
    if (kind_a == 4) {
        if (kind_b == 4)
            return (s32)(b->sign - a->sign);
        sign_a = a->sign;
        goto sign_from_a;
    }
    if (kind_b != 4) {
        if (kind_a != 2) {
            if (kind_b == 2) {
                sign_a = a->sign;
            } else {
                sign_a = a->sign;
                if (sign_a == b->sign && a->exponent <= b->exponent) {
                    if (b->exponent <= a->exponent) {
                        hi_a = a->mantissa_hi;
                        hi_b = b->mantissa_hi;
                        if (hi_b < hi_a || (hi_b == hi_a && b->mantissa_lo < a->mantissa_lo))
                            goto sign_from_a;
                        if (hi_b <= hi_a) {
                            if (hi_a != hi_b)
                                return 0;
                            if (b->mantissa_lo <= a->mantissa_lo)
                                return 0;
                        }
                    }
                    if (sign_a == 0)
                        return -1;
                    return 1;
                }
            }
sign_from_a:
            if (sign_a == 0)
                return 1;
            return -1;
        }
        if (kind_b == 2)
            return 0;
    }
    if (b->sign == 0)
        return -1;
    return 1;
}
