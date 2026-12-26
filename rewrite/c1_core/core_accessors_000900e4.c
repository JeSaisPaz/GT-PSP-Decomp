/* GT PSP EBOOT 0x000900e4 - load word at +0x0 */
#include "c1_core.h"

u32 core_accessors_000900e4(GtCoreU32_0 *self)
{
    return self->value;
}
