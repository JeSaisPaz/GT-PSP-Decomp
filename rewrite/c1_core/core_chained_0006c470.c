/* GT PSP EBOOT 0x0006c470 - store ptr +0xc float +0x34 */
#include "c1_core.h"

GtCoreF32_34 * core_chained_0006c470(GtCorePtr_c *self, float value)
{
    GtCoreF32_34 *inner = (GtCoreF32_34 *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
