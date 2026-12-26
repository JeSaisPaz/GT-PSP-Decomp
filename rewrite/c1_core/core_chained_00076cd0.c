/* GT PSP EBOOT 0x00076cd0 - store ptr +0x4 word +0x8 */
#include "c1_core.h"

GtCoreU32_8 * core_chained_00076cd0(GtCorePtr_4 *self, u32 value)
{
    GtCoreU32_8 *inner = (GtCoreU32_8 *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
