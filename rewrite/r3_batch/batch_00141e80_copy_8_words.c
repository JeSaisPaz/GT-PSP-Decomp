/* GT PSP EBOOT 0x00141E80 - copy 8 words into owner+0x4D0 and clear +0x72C. */
#include "r3_batch.h"

void batch_00141e80_copy_8_words(R3CarHolder *self, const R3WordBlock *source)
{
    R3CarPhysics *object = GT_LOAD_P(R3CarPhysics, self->car);
    R3CarSubBlock *target = &object->block_4D0;
    u32 i;
    for (i = 0u; i < 8u; ++i)
        target->words[i] = source->words[i];
    object->field_72C = 0u;
}
