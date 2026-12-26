/* GT PSP EBOOT 0x00236338 - store byte at +0x24 */
#include "c1_core.h"

void core_leaves_00236338(GtCoreU8_24 *self, u32 value)
{
    self->value = (u8)value;
}
