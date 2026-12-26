/* GT PSP EBOOT 0x000670ec - store ptr +0x4 float +0x148 */
#include "c1_core.h"

GtCoreF32_148 * core_chained_000670ec(GtCorePtr_4 *self, float value)
{
    GtCoreF32_148 *inner = (GtCoreF32_148 *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
