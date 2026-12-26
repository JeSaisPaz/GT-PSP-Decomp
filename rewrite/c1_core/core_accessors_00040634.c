/* GT PSP EBOOT 0x00040634 - load word at +0x14 */
#include "c1_core.h"

u32 core_accessors_00040634(GtCoreU32_14 *self)
{
    return self->value;
}
