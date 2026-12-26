/* GT PSP EBOOT 0x0007dd04 - store ptr +0xc float +0x16e4 */
#include "c1_core.h"

GtCoreF32_16e4 * core_chained_0007dd04(GtCorePtr_c *self, float value)
{
    GtCoreF32_16e4 *inner = (GtCoreF32_16e4 *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
