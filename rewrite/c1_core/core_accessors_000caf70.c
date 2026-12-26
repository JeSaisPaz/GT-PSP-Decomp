/* GT PSP EBOOT 0x000caf70 - load word at +0xac */
#include "c1_core.h"

u32 core_accessors_000caf70(GtCoreU32_ac *self)
{
    return self->value;
}
