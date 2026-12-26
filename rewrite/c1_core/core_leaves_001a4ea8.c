/* GT PSP EBOOT 0x001a4ea8 - load byte at +0x60 */
#include "c1_core.h"

u32 core_leaves_001a4ea8(GtCoreU8_60 *self)
{
    return self->value;
}
