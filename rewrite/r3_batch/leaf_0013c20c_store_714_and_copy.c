/* GT PSP EBOOT 0x0013C20C - store value into car physics +0x714 and copy it to +0x718. */
#include "r3_batch.h"

void leaf_0013c20c_store_714_and_copy(R3CarHolder *self, float value)
{
    GT_LOAD_P(R3CarPhysics, self->car)->value_714 = value;
    batch_0013c1fc_copy_714_to_718(self);
}
