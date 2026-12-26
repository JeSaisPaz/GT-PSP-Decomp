/* GT PSP EBOOT 0x000caf50 - store byte at +0x95 */
#include "c1_core.h"

void core_leaves_000caf50(GtCoreU8_95 *self, u32 value)
{
    self->value = (u8)value;
}
