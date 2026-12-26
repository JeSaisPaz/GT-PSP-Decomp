/* GT PSP EBOOT 0x0006c464 - store ptr +0xc float +0x30 */
#include "c1_core.h"

GtCoreF32_30 * core_chained_0006c464(GtCorePtr_c *self, float value)
{
    GtCoreF32_30 *inner = (GtCoreF32_30 *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
