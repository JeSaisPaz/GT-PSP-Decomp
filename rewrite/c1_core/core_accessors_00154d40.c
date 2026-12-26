/* GT PSP EBOOT 0x00154d40 - load word at +0x24 */
#include "c1_core.h"

u32 core_accessors_00154d40(GtCoreU32_24 *self)
{
    return self->value;
}
