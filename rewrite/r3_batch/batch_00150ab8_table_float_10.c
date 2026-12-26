/* GT PSP EBOOT 0x00150AB8 - float at table 0x08CF334C + 28*byte(owner+0x778) + 0x10. */
#include "r3_batch.h"

float batch_00150ab8_table_float_10(R3CarHolder *self)
{
    u32 index = GT_LOAD_P(R3CarPhysics, self->car)->state_778;
    return r3b_data_004ef34c[index].value_10;
}
