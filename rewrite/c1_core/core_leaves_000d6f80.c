/* GT PSP EBOOT 0x000d6f80 - store word at +0x5d0 */
#include "c1_core.h"

void core_leaves_000d6f80(GtCoreU32_5d0 *self, u32 value)
{
    self->value = value;
}
