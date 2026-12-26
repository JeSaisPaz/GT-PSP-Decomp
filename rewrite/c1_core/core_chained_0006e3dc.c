/* GT PSP EBOOT 0x0006e3dc - store ptr +0x5c word +0x10 */
#include "c1_core.h"

GtCoreU32_10 * core_chained_0006e3dc(GtCorePtr_5c *self, u32 value)
{
    GtCoreU32_10 *inner = (GtCoreU32_10 *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
