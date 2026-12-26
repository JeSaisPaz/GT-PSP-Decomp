/* GT PSP EBOOT 0x001a4988 - load word at +0x64 */
#include "c1_core.h"

u32 core_accessors_001a4988(GtCoreU32_64 *self)
{
    return self->value;
}
