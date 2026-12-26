/* GT PSP EBOOT 0x000ab2a4 - set fields +0x1c and +0x18 */
#include "c1_core.h"

void core_chained_000ab2a4(GtCorePair_18_1c *self, u32 first, u32 second)
{
    self->field_1c = second;
    self->field_18 = first;
}
