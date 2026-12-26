/* GT PSP EBOOT 0x00236318 - load byte at +0x24 */
#include "c1_core.h"

u32 core_leaves_00236318(GtCoreU8_24 *self)
{
    return self->value;
}
