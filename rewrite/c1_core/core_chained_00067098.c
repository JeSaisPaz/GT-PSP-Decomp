/* GT PSP EBOOT 0x00067098 - store ptr +0x4 word +0x6c */
#include "c1_core.h"

GtCoreU32_6c * core_chained_00067098(GtCorePtr_4 *self, u32 value)
{
    GtCoreU32_6c *inner = (GtCoreU32_6c *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
