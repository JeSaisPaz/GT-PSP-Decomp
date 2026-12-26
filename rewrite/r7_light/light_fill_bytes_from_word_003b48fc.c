/* GT PSP EBOOT 0x003b48fc - store the low byte of the word at value_src across [cursor, end);
 * the source word is re-read each iteration, as in the original loop. */
#include "r7_light.h"

void light_fill_bytes_from_word_003b48fc(u8 *cursor, u8 *end, u32 *value_src)
{
    for (; cursor != end; cursor = cursor + 1) {
        *cursor = (u8)*value_src;
    }
}
