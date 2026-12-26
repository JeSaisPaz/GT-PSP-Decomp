/* GT PSP EBOOT 0x0006c47c - store ptr +0xc float +0x38 */
#include "c1_core.h"

GtCoreF32_38 * core_chained_0006c47c(GtCorePtr_c *self, float value)
{
    GtCoreF32_38 *inner = (GtCoreF32_38 *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
