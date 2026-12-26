/* 0x00326370: scatter/restore a header word. */
#include "save.h"

void save_header_word_swap(void *base, u32 end, void *word, u32 count, float scale)
{
    u32 diff = end - count;
    u32 offset = (u32)(s32)((float)diff * scale);
    save_swap_bytes_tail(base, end, word, count, offset);
}
