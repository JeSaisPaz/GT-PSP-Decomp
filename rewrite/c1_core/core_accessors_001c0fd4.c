/* GT PSP EBOOT 0x001c0fd4 - load word at +0x38 */
#include "c1_core.h"

u32 core_accessors_001c0fd4(GtCoreU32_38 *self)
{
    return self->value;
}
