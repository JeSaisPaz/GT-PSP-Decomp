/* GT PSP EBOOT 0x001735b8 - word at self+0x15C+4*index. */
#include "r3_leaves.h"

u32 leaf_001735b8_word_15c_index(R3UpdateContext *self, u32 index)
{
    return self->words_15C[index];
}
