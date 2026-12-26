/* GT PSP EBOOT 0x000eb910 - load byte at +0xc8 */
#include "c1_core.h"

u32 core_leaves_000eb910(GtCoreU8_c8 *self)
{
    return self->value;
}
