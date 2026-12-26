/* GT PSP EBOOT 0x00067074 - store ptr +0x4 word +0x7c */
#include "c1_core.h"

GtCoreU32_7c * core_chained_00067074(GtCorePtr_4 *self, u32 value)
{
    GtCoreU32_7c *inner = (GtCoreU32_7c *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
