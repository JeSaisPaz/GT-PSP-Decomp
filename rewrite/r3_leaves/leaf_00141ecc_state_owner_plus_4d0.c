/* GT PSP EBOOT 0x00141ecc - owner pointer plus 0x4D0. */
#include "r3_leaves.h"

R3CarSubBlock *leaf_00141ecc_state_owner_plus_4d0(R3CarHolder *self)
{
    return &GT_LOAD_P(R3CarPhysics, self->car)->block_4D0;
}
