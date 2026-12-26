/* GT PSP EBOOT 0x00123120 - load word at +0x1fa4 */
#include "c1_core.h"

u32 core_accessors_00123120(GtCoreU32_1fa4 *self)
{
    return self->value;
}
