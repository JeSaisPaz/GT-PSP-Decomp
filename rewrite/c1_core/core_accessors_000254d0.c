/* GT PSP EBOOT 0x000254d0 - load word at +0x18 */
#include "c1_core.h"

u32 core_accessors_000254d0(GtCoreU32_18 *self)
{
    return self->value;
}
