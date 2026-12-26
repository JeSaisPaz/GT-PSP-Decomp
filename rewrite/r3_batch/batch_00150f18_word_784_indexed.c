/* GT PSP EBOOT 0x00150F18 - float at owner + 4*index + 0x784. */
#include "r3_batch.h"

float batch_00150f18_word_784_indexed(R3CarHolder *self, u32 index)
{
    return GT_LOAD_P(R3CarPhysics, self->car)->tail_784[index];
}
