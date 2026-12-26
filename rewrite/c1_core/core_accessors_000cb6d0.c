/* GT PSP EBOOT 0x000cb6d0 - load word at +0x128 */
#include "c1_core.h"

u32 core_accessors_000cb6d0(GtCoreU32_128 *self)
{
    return self->value;
}
