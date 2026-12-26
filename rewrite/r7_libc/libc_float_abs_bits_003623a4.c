/* GT PSP EBOOT 0x003623a4 - clear the sign bit of a float word */
#include "r7_libc.h"
#include "../include/gt_fpu.h"

float libc_float_abs_bits_003623a4(float value)
{
    return gt_fpu_from_bits(gt_fpu_bits(value) & 0x7fffffffu);
}
