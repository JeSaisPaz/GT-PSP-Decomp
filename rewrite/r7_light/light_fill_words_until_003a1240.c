/* GT PSP EBOOT 0x003a1240 - fill [cursor, end) with the word stored at value_src. */
#include "r7_light.h"

void light_fill_words_until_003a1240(u32 *cursor, u32 *end, u32 *value_src)
{
    u32 value = *value_src;

    while (cursor != end) {
        *cursor = value;
        cursor = cursor + 1;
    }
}
