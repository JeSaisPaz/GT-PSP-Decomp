/* GT PSP EBOOT 0x0005afec - store ptr +0x0 word +0x3f9c */
#include "c1_core.h"

GtCoreU32_3f9c * core_chained_0005afec(GtCorePtr_0 *self, u32 value)
{
    GtCoreU32_3f9c *inner = (GtCoreU32_3f9c *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
