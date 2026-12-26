/* GT PSP EBOOT 0x00143b44 - store ptr +0x8 float +0x778 */
#include "c1_core.h"

GtCoreF32_778 * core_chained_00143b44(GtCorePtr_8 *self, float value)
{
    GtCoreF32_778 *inner = (GtCoreF32_778 *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
