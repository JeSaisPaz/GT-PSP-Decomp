/* GT PSP EBOOT 0x000992a0 - load byte at +0x2 */
#include "c1_core.h"

u32 core_leaves_000992a0(GtCoreU8_2 *self)
{
    return self->value;
}
