/* GT PSP EBOOT 0x0037fb24 - copy a byte range */
#include "r7_audio.h"

void audio_copy_bytes_0037fb24(u8 *dst, const u8 *src, u32 count)
{
    u32 i;

    for (i = 0; i != count; i++) {
        *dst = *src;
        src++;
        dst++;
    }
}
