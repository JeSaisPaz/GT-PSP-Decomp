/* GT PSP EBOOT 0x00173270 - word at self+0x8C+4*index. */
#include "r3_leaves.h"

u32 leaf_00173270_word_8c_index(R3UpdateContext *self, u32 index)
{
    return self->words_8C[index];
}
