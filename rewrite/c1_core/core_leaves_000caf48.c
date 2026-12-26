/* GT PSP EBOOT 0x000caf48 - load byte at +0x95 */
#include "c1_core.h"

u32 core_leaves_000caf48(GtCoreU8_95 *self)
{
    return self->value;
}
