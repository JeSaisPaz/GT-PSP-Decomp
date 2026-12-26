/* GT PSP EBOOT 0x00066f48 - store ptr +0x4 word +0x80 */
#include "c1_core.h"

GtCoreU32_80 * core_chained_00066f48(GtCorePtr_4 *self, u32 value)
{
    GtCoreU32_80 *inner = (GtCoreU32_80 *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
