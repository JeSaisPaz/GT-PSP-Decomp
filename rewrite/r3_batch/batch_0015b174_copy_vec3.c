/* GT PSP EBOOT 0x0015B174 - copy owner+0x10..+0x18 three floats to out. */
#include "r3_batch.h"

void batch_0015b174_copy_vec3(R3CarHolder *self, float *out)
{
    const R3CarPhysics *owner = GT_LOAD_P(R3CarPhysics, self->car);
    out[0] = owner->value_10;
    out[1] = owner->value_14;
    out[2] = owner->value_18;
}
