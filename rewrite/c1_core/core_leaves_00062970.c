/* GT PSP EBOOT 0x00062970 - load byte at +0x3fcc */
#include "c1_core.h"

u32 core_leaves_00062970(GtCoreU8_3fcc *self)
{
    return self->value;
}
