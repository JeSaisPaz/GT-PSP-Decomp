/* GT PSP EBOOT 0x002180f4 - load word at +0x14 */
#include "c1_core.h"

u32 core_accessors_002180f4(GtCoreU32_14 *self)
{
    return self->value;
}
