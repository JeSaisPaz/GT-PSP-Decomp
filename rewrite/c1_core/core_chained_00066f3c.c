/* GT PSP EBOOT 0x00066f3c - store ptr +0x4 word +0x44 */
#include "c1_core.h"

GtCoreU32_44 * core_chained_00066f3c(GtCorePtr_4 *self, u32 value)
{
    GtCoreU32_44 *inner = (GtCoreU32_44 *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
