/* GT PSP EBOOT 0x000d75cc - store word at +0x5cc */
#include "c1_core.h"

void core_leaves_000d75cc(GtCoreU32_5cc *self, u32 value)
{
    self->value = value;
}
