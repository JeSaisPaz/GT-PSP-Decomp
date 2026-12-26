/* GT PSP EBOOT 0x001516F4 - when the race group mode is not 1, reset the state owner; returns 0.0f. */
#include "r3_batch.h"

float leaf_001516f4_owner_validate_and_reset(R3CarHolder *self)
{
    if (r3_fn_00149074(GT_LOAD_P(struct R3RaceGroup, self->group_00)) == 0u)
        r3_fn_00141ecc(self);
    return 0.0f;
}
