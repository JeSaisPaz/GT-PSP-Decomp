/* GT PSP EBOOT 0x001735c8 - store value at self+0x15C+4*index. */
#include "r3_leaves.h"

void leaf_001735c8_set_word_15c_index(R3UpdateContext *self, u32 index, u32 value)
{
    self->words_15C[index] = value;
}
