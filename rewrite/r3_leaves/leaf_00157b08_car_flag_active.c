/* GT PSP EBOOT 0x00157B08 - true when 0x15759C holds, the global flag is set and car word +0x778 is non-zero. */
#include "r3_leaves.h"

u32 leaf_00157b08_car_flag_active(const R3CarHolder *self)
{
    if (r3_fn_0015759c(self) == 0u)
        return 0u;
    if (r3_global_004ef5a0 == 0u)
        return 0u;
    if (GT_LOAD_P(R3CarPhysics, self->car)->word_778 == 0u)
        return 0u;
    return 1u;
}
