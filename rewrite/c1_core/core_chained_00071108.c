/* GT PSP EBOOT 0x00071108 - store ptr +0x0 word +0x4 */
#include "c1_core.h"

GtCoreU32_4 * core_chained_00071108(GtCorePtr_0 *self, u32 value)
{
    GtCoreU32_4 *inner = (GtCoreU32_4 *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
