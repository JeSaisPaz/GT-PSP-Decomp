/* GT PSP EBOOT 0x00141ee8 - clear owner words at +0x728 and +0x724. */
#include "r3_leaves.h"

void leaf_00141ee8_state_clear_724_728(R3CarHolder *self)
{
    GT_LOAD_P(R3CarPhysics, self->car)->field_728 = 0u;
    GT_LOAD_P(R3CarPhysics, self->car)->field_724 = 0u;
}
