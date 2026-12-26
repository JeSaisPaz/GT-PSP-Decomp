/* GT PSP EBOOT 0x00067080 - ptr +0x4 word +0x7c */
#include "c1_core.h"

u32 core_chained_00067080(GtCorePtr_4 *self)
{
    const GtCoreU32_7c *inner = (const GtCoreU32_7c *)GT_LOAD_P(void, self->value);
    return inner->value;
}
