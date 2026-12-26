/* GT PSP EBOOT 0x000caf68 - load word at +0xa8 */
#include "c1_core.h"

u32 core_accessors_000caf68(GtCoreU32_a8 *self)
{
    return self->value;
}
