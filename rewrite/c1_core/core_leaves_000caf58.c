/* GT PSP EBOOT 0x000caf58 - store byte at +0x94 */
#include "c1_core.h"

void core_leaves_000caf58(GtCoreU8_94 *self, u32 value)
{
    self->value = (u8)value;
}
