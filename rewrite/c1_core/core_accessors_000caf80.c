/* GT PSP EBOOT 0x000caf80 - load word at +0xe0 */
#include "c1_core.h"

u32 core_accessors_000caf80(GtCoreU32_e0 *self)
{
    return self->value;
}
