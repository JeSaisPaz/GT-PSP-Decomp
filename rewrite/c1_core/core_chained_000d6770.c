/* GT PSP EBOOT 0x000d6770 - set fields +0x124 and +0x118 */
#include "c1_core.h"

void core_chained_000d6770(GtCorePair_118_124 *self, u32 first, u32 second)
{
    self->field_124 = second;
    self->field_118 = first;
}
