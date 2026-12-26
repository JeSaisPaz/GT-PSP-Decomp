/* GT PSP EBOOT 0x00173358 - store value at self+0x8C+4*index. */
#include "r3_leaves.h"

void leaf_00173358_set_word_8c_index(R3UpdateContext *self, u32 index, u32 value)
{
    self->words_8C[index] = value;
}
