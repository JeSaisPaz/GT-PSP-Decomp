/* GT PSP EBOOT 0x000d677c - set fields +0x128 and +0x11c */
#include "c1_core.h"

void core_chained_000d677c(GtCorePair_11c_128 *self, u32 first, u32 second)
{
    self->field_128 = second;
    self->field_11c = first;
}
