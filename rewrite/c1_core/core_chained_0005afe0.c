/* GT PSP EBOOT 0x0005afe0 - store ptr +0x0 word +0x3f98 */
#include "c1_core.h"

GtCoreU32_3f98 * core_chained_0005afe0(GtCorePtr_0 *self, u32 value)
{
    GtCoreU32_3f98 *inner = (GtCoreU32_3f98 *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
