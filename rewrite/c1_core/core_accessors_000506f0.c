/* GT PSP EBOOT 0x000506f0 - load word at +0x14 */
#include "c1_core.h"

u32 core_accessors_000506f0(GtCoreU32_14 *self)
{
    return self->value;
}
