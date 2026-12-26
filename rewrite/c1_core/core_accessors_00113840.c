/* GT PSP EBOOT 0x00113840 - load word at +0x10 */
#include "c1_core.h"

u32 core_accessors_00113840(GtCoreU32_10 *self)
{
    return self->value;
}
