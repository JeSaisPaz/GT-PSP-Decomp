/* GT PSP EBOOT 0x0009d408 - set fields +0x28 and +0x24 */
#include "c1_core.h"

void core_chained_0009d408(GtCorePair_24_28 *self, u32 first, u32 second)
{
    self->field_28 = second;
    self->field_24 = first;
}
