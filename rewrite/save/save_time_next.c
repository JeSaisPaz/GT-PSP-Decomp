/* GT PSP EBOOT 0x0031AD60 - advance the rolling counter (x*17+17) and return its CRC-32. */
#include "save.h"

u32 save_time_next(u32 *state)
{
    u32 next = *state * 0x11u + 0x11u;
    *state = next;
    return save_crc32_word(next);
}
