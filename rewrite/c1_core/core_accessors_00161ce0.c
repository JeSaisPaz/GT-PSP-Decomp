/* GT PSP EBOOT 0x00161ce0 - load word at +0x4c */
#include "c1_core.h"

u32 core_accessors_00161ce0(GtCoreU32_4c *self)
{
    return self->value;
}
