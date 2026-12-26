/* GT PSP EBOOT 0x00061f44 - load byte at +0x18 */
#include "c1_core.h"

u32 core_leaves_00061f44(GtCoreU8_18 *self)
{
    return self->value;
}
