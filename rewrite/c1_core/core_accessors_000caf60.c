/* GT PSP EBOOT 0x000caf60 - load word at +0xbc */
#include "c1_core.h"

u32 core_accessors_000caf60(GtCoreU32_bc *self)
{
    return self->value;
}
