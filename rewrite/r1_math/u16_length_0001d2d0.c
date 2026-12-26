/* GT PSP EBOOT 0x0001d2d0 - count non-zero u16 words before the first zero (UTF-16 length scan). */
#include "r1_math.h"

u32 r1_u16_length_0001d2d0(const u16 *words)
{
    u32 count = 0;

    while (*words != 0) {
        words++;
        count++;
    }
    return count;
}
