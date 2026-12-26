/* GT PSP EBOOT 0x000f4938 - clear byte at +0xa */
#include "c1_core.h"

void core_leaves_000f4938(GtCoreU8_a *self)
{
    self->value = 0;
}
