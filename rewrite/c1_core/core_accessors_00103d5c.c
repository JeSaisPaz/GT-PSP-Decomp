/* GT PSP EBOOT 0x00103d5c - load word at +0x2c */
#include "c1_core.h"

u32 core_accessors_00103d5c(GtCoreU32_2c *self)
{
    return self->value;
}
