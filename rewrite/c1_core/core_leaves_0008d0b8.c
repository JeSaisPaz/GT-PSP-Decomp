/* GT PSP EBOOT 0x0008d0b8 - clear byte at +0x6b */
#include "c1_core.h"

void core_leaves_0008d0b8(GtCoreU8_6b *self)
{
    self->value = 0;
}
