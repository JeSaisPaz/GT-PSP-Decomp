/* GT PSP EBOOT 0x00042e50 - load word at +0x14 */
#include "c1_core.h"

u32 core_accessors_00042e50(GtCoreU32_14 *self)
{
    return self->value;
}
