/* GT PSP EBOOT 0x000d6160 - load word at +0x5a4 */
#include "c1_core.h"

u32 core_accessors_000d6160(GtCoreU32_5a4 *self)
{
    return self->value;
}
