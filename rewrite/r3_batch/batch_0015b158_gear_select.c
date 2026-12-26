/* GT PSP EBOOT 0x0015B158 - 4 or 5 depending on owner+0x67A == 0x14. */
#include "r3_batch.h"

u32 batch_0015b158_gear_select(R3CarHolder *self)
{
    return GT_LOAD_P(R3CarPhysics, self->car)->byte_67A == 0x14u ? 4u : 5u;
}
