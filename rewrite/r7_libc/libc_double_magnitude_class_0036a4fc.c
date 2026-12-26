/* GT PSP EBOOT 0x0036a4fc - classify the magnitude of a split double */
#include "r7_libc.h"

u32 libc_double_magnitude_class_0036a4fc(u32 low, u32 high)
{
    u32 folded;

    folded = (((u32)(-low) | low) >> 31) | (high & 0x7fffffffu);
    return (0x7ff00000u - folded) >> 31;
}
