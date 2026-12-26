/* GT PSP EBOOT 0x000d5f80 - load word at +0x59c */
#include "c1_core.h"

u32 core_accessors_000d5f80(GtCoreU32_59c *self)
{
    return self->value;
}
