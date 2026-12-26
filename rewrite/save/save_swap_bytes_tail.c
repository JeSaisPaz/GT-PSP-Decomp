/* GT PSP EBOOT 0x00326330 - swap count bytes between word and base+offset. */
#include "save.h"

void save_swap_bytes_tail(void *base, u32 unused_end, void *word, u32 count, u32 offset)
{
    u8 *a = (u8 *)base + offset;
    u8 *b = (u8 *)word;
    u32 i;
    (void)unused_end;
    for (i = 0; i < count; i++) {
        u8 t = a[i];
        a[i] = b[i];
        b[i] = t;
    }
}
