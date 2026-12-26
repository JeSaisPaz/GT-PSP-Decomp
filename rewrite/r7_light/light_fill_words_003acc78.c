/* GT PSP EBOOT 0x003acc78 - fill [cursor, end) with the single word at value_src (amt911 fill_words). */
#include "r7_light.h"

void light_fill_words_003acc78(u32 *cursor, u32 *end, u32 *value_src)
{
    u32 value = *value_src;

    if (cursor != end) {
        *cursor = value;
        while (cursor = cursor + 1, end != cursor) {
            *cursor = value;
        }
    }
}
