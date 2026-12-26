/* GT PSP EBOOT 0x000672e8 - store ptr +0x4 word +0xc */
#include "c1_core.h"

GtCoreU32_c * core_chained_000672e8(GtCorePtr_4 *self, u32 value)
{
    GtCoreU32_c *inner = (GtCoreU32_c *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
