/* GT PSP EBOOT 0x0036acb0 - whether a float is a NaN */
#include "r7_libc.h"

u32 libc_float_is_nan_0036acb0(float value)
{
    u32 bits;

    bits = r7lc_to_bits(value);
    return (u8) (0x7f800000 < ((s32) ((bits & 0x7fffffffu))));
}
