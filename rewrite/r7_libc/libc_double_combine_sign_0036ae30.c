/* GT PSP EBOOT 0x0036ae30 - combine a mantissa word with another word's sign */
#include "r7_libc.h"
#include "../include/gt_fpu.h"

float libc_double_combine_sign_0036ae30(float magnitude, float sign)
{
    return gt_fpu_from_bits((gt_fpu_bits(magnitude) & 0x7fffffffu) | (gt_fpu_bits(sign) & 0x80000000u));
}
