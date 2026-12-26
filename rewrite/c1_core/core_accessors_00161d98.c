/* GT PSP EBOOT 0x00161d98 - load word at +0x50 */
#include "c1_core.h"

u32 core_accessors_00161d98(GtCoreU32_50 *self)
{
    return self->value;
}
