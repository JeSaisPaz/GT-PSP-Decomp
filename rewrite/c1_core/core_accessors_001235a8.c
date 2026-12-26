/* GT PSP EBOOT 0x001235a8 - load word at +0x1fb0 */
#include "c1_core.h"

u32 core_accessors_001235a8(GtCoreU32_1fb0 *self)
{
    return self->value;
}
