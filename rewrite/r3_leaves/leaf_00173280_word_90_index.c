/* GT PSP EBOOT 0x00173280 - word at self+0x90+4*index. */
#include "r3_leaves.h"

u32 leaf_00173280_word_90_index(R3UpdateContext *self, u32 index)
{
    return self->words_90[index];
}
