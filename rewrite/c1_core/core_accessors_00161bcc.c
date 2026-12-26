/* GT PSP EBOOT 0x00161bcc - load word at +0x50 */
#include "c1_core.h"

u32 core_accessors_00161bcc(GtCoreU32_50 *self)
{
    return self->value;
}
