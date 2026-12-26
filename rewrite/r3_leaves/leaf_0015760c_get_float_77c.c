/* GT PSP EBOOT 0x0015760C - expose car float +0x77c when 0x15759C and the global flag hold. */
#include "r3_leaves.h"

u32 leaf_0015760c_get_float_77c(const R3CarHolder *self, float *out)
{
    if (r3_fn_0015759c(self) == 0u || r3_global_004ef5cc == 0u)
        return 0u;
    *out = GT_LOAD_P(R3CarPhysics, self->car)->float_77C;
    return 1u;
}
