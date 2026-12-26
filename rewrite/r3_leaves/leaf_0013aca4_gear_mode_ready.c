/* GT PSP EBOOT 0x0013ACA4 - whether the car's gear profile byte +0x11 is 3. */
#include "r3_leaves.h"

u32 leaf_0013aca4_gear_mode_ready(const R3CarHolder *self)
{
    return r3_fn_0013ab40(&GT_LOAD_P(R3CarSpec, self->spec)->gear_profile);
}
