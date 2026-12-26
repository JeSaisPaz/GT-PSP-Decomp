/* GT PSP EBOOT 0x001511b0 - word +0x4 plus 2176 */
#include "c1_core.h"

u32 core_accessors_001511b0(GtCoreU32_4 *self)
{
    return self->value + 0x880u;
}
