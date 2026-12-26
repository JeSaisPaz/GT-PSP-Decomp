/* GT PSP EBOOT 0x001575B0 - expose car float +0x780 when 0x15759C and the global flag hold. */
#include "r3_leaves.h"

u32 leaf_001575b0_get_float_780(const R3CarHolder *self, float *out)
{
    if (r3_fn_0015759c(self) == 0u || r3_global_004ef5dc == 0u)
        return 0u;
    *out = GT_LOAD_P(R3CarPhysics, self->car)->float_780;
    return 1u;
}
