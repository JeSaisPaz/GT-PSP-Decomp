/* GT PSP EBOOT 0x0036a27c - test the high word of a double against its exponent range */
#include "r7_libc.h"

u32 libc_double_high_flag_0036a27c(u32 unused, u32 high)
{
    (void)unused;
    return ((high & 0x7fffffffu) + 0x80100000u) >> 31;
}
