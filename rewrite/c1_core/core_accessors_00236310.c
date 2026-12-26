/* GT PSP EBOOT 0x00236310 - load word at +0x1c */
#include "c1_core.h"

u32 core_accessors_00236310(GtCoreU32_1c *self)
{
    return self->value;
}
