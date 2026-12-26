/* GT PSP EBOOT 0x00066f24 - store ptr +0x4 word +0x34 */
#include "c1_core.h"

GtCoreU32_34 * core_chained_00066f24(GtCorePtr_4 *self, u32 value)
{
    GtCoreU32_34 *inner = (GtCoreU32_34 *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
