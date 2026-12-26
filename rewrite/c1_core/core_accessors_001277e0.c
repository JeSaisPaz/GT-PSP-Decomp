/* GT PSP EBOOT 0x001277e0 - load word at +0x10 */
#include "c1_core.h"

u32 core_accessors_001277e0(GtCoreU32_10 *self)
{
    return self->value;
}
