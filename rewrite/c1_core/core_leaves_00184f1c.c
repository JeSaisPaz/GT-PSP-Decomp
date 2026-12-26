/* GT PSP EBOOT 0x00184f1c - load byte at +0x1ea */
#include "c1_core.h"

u32 core_leaves_00184f1c(GtCoreU8_1ea *self)
{
    return self->value;
}
