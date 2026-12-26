/* GT PSP EBOOT 0x00149048 - load word at +0xdc */
#include "c1_core.h"

u32 core_accessors_00149048(GtCoreU32_dc *self)
{
    return self->value;
}
