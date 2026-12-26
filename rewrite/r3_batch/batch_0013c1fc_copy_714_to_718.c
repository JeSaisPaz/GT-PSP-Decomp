/* GT PSP EBOOT 0x0013C1FC - copy owner float +0x714 to +0x718. */
#include "r3_batch.h"

void batch_0013c1fc_copy_714_to_718(R3CarHolder *self)
{
    R3CarPhysics *o = GT_LOAD_P(R3CarPhysics, self->car);
    o->value_718 = o->value_714;
}
