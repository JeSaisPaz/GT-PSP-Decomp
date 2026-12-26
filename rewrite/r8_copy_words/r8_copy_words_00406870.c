/* GT PSP EBOOT 0x00406870 - r8_copy_words_00406870 */
#include "r8_copy_words.h"

u32 *r8_copy_words_00406870(u32 *first, u32 *last, u32 *out)
{
    while (first != last) {
        if (out != 0)
            *out = *first;
        first += 1;
        out += 1;
    }
    return out;
}
