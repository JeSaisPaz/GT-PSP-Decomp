/* GT PSP EBOOT 0x0006e3e8 - ptr +0x5c + 0x8 */
#include "c1_core.h"

u8 * core_chained_0006e3e8(GtCorePtr_5c *self)
{
    return (u8 *)GT_LOAD_P(void, self->value) + 0x8;
}
