/* GT PSP EBOOT 0x000caf78 - load word at +0xa0 */
#include "c1_core.h"

u32 core_accessors_000caf78(GtCoreU32_a0 *self)
{
    return self->value;
}
