/* GT PSP EBOOT 0x000fa398 - ptr +0x0 word +0x3c */
#include "c1_core.h"

u32 core_accessors_000fa398(GtCorePtr_0 *self)
{
    const GtCoreU32_3c *inner = (const GtCoreU32_3c *)GT_LOAD_P(void, self->value);
    return inner->value;
}
