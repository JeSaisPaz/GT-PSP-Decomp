/* GT PSP EBOOT 0x00127768 - load byte at +0x4 */
#include "c1_core.h"

u32 core_leaves_00127768(GtCoreU8_4 *self)
{
    return self->value;
}
