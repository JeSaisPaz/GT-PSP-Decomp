/* GT PSP EBOOT 0x0036ac94 - whether a float is finite */
#include "r7_libc.h"

u32 libc_float_is_finite_0036ac94(float value)
{
    u32 bits;

    bits = r7lc_to_bits(value);
    return (u8) (((s32) ((bits & 0x7fffffffu))) < 0x7f800000);
}
