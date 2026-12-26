/* GT PSP EBOOT 0x00153148 - clear owner+0x737. */
#include "r3_leaves.h"

void leaf_00153148_clear_shift_light_flag(R3CarHolder *self)
{
    GT_LOAD_P(R3CarPhysics, self->car)->byte_737 = 0u;
}
