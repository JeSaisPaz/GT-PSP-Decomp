/* GT PSP EBOOT 0x000d6d9c - store byte at +0x44 */
#include "c1_core.h"

void core_leaves_000d6d9c(GtCoreU8_44 *self, u32 value)
{
    self->value = (u8)value;
}
