/* GT PSP EBOOT 0x00125ef8 - set fields +0x4 and +0x0 */
#include "c1_core.h"

void core_chained_00125ef8(GtCorePair_0_4 *self, u32 first, u32 second)
{
    self->field_4 = second;
    self->field_0 = first;
}
