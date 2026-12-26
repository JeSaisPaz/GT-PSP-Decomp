/* GT PSP EBOOT 0x00164a38 - load word at +0x54 */
#include "c1_core.h"

u32 core_accessors_00164a38(GtCoreU32_54 *self)
{
    return self->value;
}
