/* GT PSP EBOOT 0x003b4760 - fill a halfword range with the low 16 bits of the word at value_src. */
#include "r7_light.h"

void light_fill_hwords_trunc_003b4760(u16 *cursor, u16 *end, u32 *value_src)
{
    u16 fill = (u16)*value_src;

    if (cursor != end) {
        *cursor = fill;
        while (cursor = cursor + 1, end != cursor) {
            *cursor = fill;
        }
    }
}
