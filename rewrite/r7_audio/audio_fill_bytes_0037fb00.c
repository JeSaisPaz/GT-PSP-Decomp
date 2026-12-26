/* GT PSP EBOOT 0x0037fb00 - fill a byte range with one value */
#include "r7_audio.h"

void audio_fill_bytes_0037fb00(u8 *dst, u8 value, u32 count)
{
    u32 i;

    for (i = 0; i != count; i++) {
        *dst = value;
        dst++;
    }
}
