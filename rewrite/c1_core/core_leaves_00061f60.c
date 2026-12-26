/* GT PSP EBOOT 0x00061f60 - load byte at +0x19 */
#include "c1_core.h"

u32 core_leaves_00061f60(GtCoreU8_19 *self)
{
    return self->value;
}
