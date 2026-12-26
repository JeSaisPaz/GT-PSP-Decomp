/* GT PSP EBOOT 0x0006f8dc - store ptr +0xc word +0x8 */
#include "c1_core.h"

GtCoreU32_8 * core_chained_0006f8dc(GtCorePtr_c *self, u32 value)
{
    GtCoreU32_8 *inner = (GtCoreU32_8 *)GT_LOAD_P(void, self->value);
    inner->value = value;
    return inner;
}
