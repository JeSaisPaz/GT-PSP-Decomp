/* GT PSP EBOOT 0x003ad6ec - fill a byte range with the low byte of the word at value_src. */
#include "r7_light.h"

void light_fill_bytes_trunc_003ad6ec(u8 *cursor, u8 *end, u32 *value_src)
{
    u8 fill = (u8)*value_src;

    if (cursor != end) {
        *cursor = fill;
        while (cursor = cursor + 1, cursor != end) {
            *cursor = fill;
        }
    }
}
