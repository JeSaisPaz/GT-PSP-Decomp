/* GT PSP EBOOT 0x000e3f14 - load word at +0x2b8 */
#include "c1_core.h"

u32 core_accessors_000e3f14(GtCoreU32_2b8 *self)
{
    return self->value;
}
