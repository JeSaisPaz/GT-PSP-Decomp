/* GT PSP EBOOT 0x000d6168 - load word at +0x5a0 */
#include "c1_core.h"

u32 core_accessors_000d6168(GtCoreU32_5a0 *self)
{
    return self->value;
}
