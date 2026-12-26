/* GT PSP EBOOT 0x00173260 - load word at +0x180 */
#include "c1_core.h"

u32 core_accessors_00173260(GtCoreU32_180 *self)
{
    return self->value;
}
